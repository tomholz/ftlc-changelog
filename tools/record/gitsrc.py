"""Read-only access to the upstream FTLC clone: trees, files and differences of tags."""
import subprocess


class Upstream:
    def __init__(self, path):
        self.path = path
        self._trees = {}
        self._texts = {}

    def git(self, *args, text=True):
        r = subprocess.run(("git", "-C", self.path, "-c", "core.quotepath=off") + args, check=True,
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        return r.stdout.decode("utf-8", "replace") if text else r.stdout

    def tags(self):
        """Release tags, oldest first (by version number)."""
        names = [t for t in self.git("tag", "--list").split() if _is_version(t)]
        return sorted(names, key=version_key)

    def commit(self, tag):
        sha, tree, author_time, commit_time, subject = self.git(
            "log", "-1", "--format=%H%n%T%n%aI%n%cI%n%s", tag + "^{commit}").rstrip("\n").split("\n", 4)
        parents = self.git("log", "-1", "--format=%P", tag + "^{commit}").split()
        return {"sha": sha, "tree": tree, "author_time": author_time, "commit_time": commit_time,
                "subject": subject, "parents": parents}

    def tree(self, tag):
        """{path: (blob id, size)} of every file of a tag."""
        if tag not in self._trees:
            files = {}
            for entry in self.git("ls-tree", "-r", "-l", "-z", tag).split("\0"):
                if not entry:
                    continue
                meta, path = entry.split("\t", 1)
                _mode, kind, blob, size = meta.split()
                if kind == "blob":
                    files[path] = (blob, int(size))
            self._trees[tag] = files
        return self._trees[tag]

    def read(self, tag, path):
        """Text of a file of a tag, or None if the tag has no such file."""
        return self.read_many(tag, [path]).get(path)

    def read_many(self, tag, paths):
        """{path: text} for the given files of a tag (files the tag does not have are left out)."""
        tree = self.tree(tag)
        want = [p for p in paths if p in tree and (tag, p) not in self._texts]
        if want:
            request = "".join(tree[p][0] + "\n" for p in want).encode()
            r = subprocess.run(("git", "-C", self.path, "cat-file", "--batch"), input=request, check=True,
                               stdout=subprocess.PIPE)
            data, at = r.stdout, 0
            for p in want:
                eol = data.index(b"\n", at)
                size = int(data[at:eol].split()[2])
                self._texts[(tag, p)] = data[eol + 1:eol + 1 + size].decode("utf-8", "replace")
                at = eol + 1 + size + 1
        return {p: self._texts[(tag, p)] for p in paths if (tag, p) in self._texts}

    def paths(self, tag, prefix="", suffixes=None):
        return sorted(p for p in self.tree(tag)
                      if p.startswith(prefix) and (suffixes is None or p.endswith(tuple(suffixes))))

    def notes(self, tag):
        """(where, text) of upstream's release notes at a tag, newest release first. Up to 0.5.7 they are one file,
        docs/changes.md; from 0.5.8 on docs/changes/v<version>.md, one file per release, joined here."""
        one = "docs/changes.md"
        if one in self.tree(tag):
            return one, self.read(tag, one)
        files = [p for p in self.paths(tag, "docs/changes/v", (".md",)) if _is_version(p[len("docs/changes/v"):-3])]
        files.sort(key=lambda p: version_key(p[len("docs/changes/v"):-3]), reverse=True)
        texts = self.read_many(tag, files)
        return "docs/changes/", "\n".join(texts[p].rstrip("\n") + "\n" for p in files) if files else None

    def forget(self, tag):
        self._trees.pop(tag, None)
        for key in [k for k in self._texts if k[0] == tag]:
            del self._texts[key]


def _is_version(t):
    parts = t.split(".")
    return len(parts) == 3 and all(p.isdigit() for p in parts)


def version_key(t):
    return tuple(int(p) for p in t.split("."))
