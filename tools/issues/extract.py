#!/usr/bin/env python3
"""extract.py: issue body -> runnable example (files, command), the version the reporter named, and the claim
(what was expected and what was got), as far as it can be read mechanically.

The issue text is data only. Nothing here runs anything; run.py runs the result inside the sandbox.
As a command it prints what it reads from single issues:  extract.py <issues.jsonl> <number>...
"""
import re, json, shlex, sys, hashlib

TOOL_VERSION = '5'
MAINTAINERS = {'jrysana'}            # upstream accounts whose comments count as the maintainer's

VERSIONS = ['0.4.22', '0.4.23', '0.4.24', '0.4.25', '0.4.26', '0.4.27', '0.4.28',
            '0.5.0', '0.5.1', '0.5.2', '0.5.3', '0.5.4', '0.5.5', '0.5.6', '0.5.7', '0.5.8', '0.5.9']
# commit dates of the tags (UTC), to infer a version when the reporter names none
TAG_TIME = dict(zip(VERSIONS, [
    '2026-12-25T19:14:59', '2026-12-26T04:56:21', '2026-12-26T14:08:48', '2026-12-26T20:21:00',
    '2026-12-27T02:44:41', '2026-12-27T09:05:36', '2026-12-27T13:05:11', '2026-12-28T15:59:54',
    '2026-12-28T17:33:01', '2026-12-28T19:52:23', '2026-12-28T22:09:05', '2026-12-29T03:23:27',
    '2026-12-29T14:00:33', '2026-12-30T07:46:41', '2026-12-30T15:22:43', '2026-12-30T18:46:25',
    '2026-12-30T23:28:10']))

CODE_LANGS = {'c', 'cpp', 'c++', 'cc', 'cxx', 'h', 'hpp', 'objc', 'cxx20', 'c23'}
ASM_LANGS = {'asm', 's', 'gas', 'assembly', 'nasm', 'x86asm', 'armasm'}
SHELL_LANGS = {'sh', 'bash', 'shell', 'console', 'zsh', 'shellsession', 'powershell'}
TEXT_LANGS = {'', 'text', 'txt', 'plain', 'plaintext', 'output', 'log'}
SRC_EXT = r'(?:cpp|cc|cxx|c\+\+|C|c|m|mm|s|S|cppm|ixx)'
HDR_EXT = r'(?:h|hpp|hh|hxx|inc|def|ipp|tpp)'
FILE_RE = re.compile(r'(?<![\w./+-])((?:[\w+-]+/)*[\w+-][\w.+-]*\.(?:' + SRC_EXT + '|' + HDR_EXT + r'|py|sh|txt|ld|map|json|mjs|js))(?![\w+-])')
FTLC_CMD = re.compile(r'^\s*(?:\$\s+|>\s+|%\s+)?(?:(?:env\s+)?(?:[A-Za-z_]\w*=\S*\s+)*)(?:\./|\S*/)?ftlc(?:\.exe)?(?:\s|$)')

SECTION_KEYS = [
    ('both', r'^(actual|expected|observed|got)\b.*\b(vs\.?|versus|and|/)\b.*\b(expected|actual|observed|got)\b'),
    ('version', r'^(ftlc\s+)?(version|versions|environment|env|tested builds?|tested on|toolchain|setup|system|host|platform)\b'),
    ('command', r'^(command|commands|command line|flags|reproduce|reproduction|reproducing|how to reproduce|steps( to reproduce)?|to reproduce|build|invocation|compile|run)\b'),
    ('source', r'^(source|sources|minimal repro\w*|reproducers?|repro|test ?case|code|example|minimal example|input|program|mre|minimal test)\b'),
    ('expected', r'^(expected|expect|should)\b'),
    ('got', r'^(got|observed|actual|result|results|output|what happens|behaviou?r)\b'),
]


class Block:
    __slots__ = ('kind', 'lang', 'text', 'section', 'label', 'pre', 'line', 'indented', 'hid', 'hnum')

    def __init__(s, kind, text, lang='', section='', label='', pre='', line=0, indented=False):
        s.kind, s.text, s.lang, s.section, s.label, s.pre, s.line, s.indented = kind, text, lang, section, label, pre, line, indented
        s.hid = 0            # number of Markdown headings above the block
        s.hnum = False       # the heading above it is a numbered part (`### 2. ...`)


def split_programs(text):
    """a block that holds several whole programs -> [(file name or None, text)], or None when it is one program.
    Two shapes are read: parts headed by `// name.cpp` lines, and one-line programs (`int main() { ... }`) that
    share the other lines."""
    main_rx = r'\bint\s+main\s*\('
    if len(re.findall(main_rx, text)) < 2: return None
    lines = text.split('\n')
    marks = [i for i, l in enumerate(lines) if re.match(r'^\s*//\s*[\w./-]+\.(?:c|cc|cpp|cxx)\s*$', l)]
    first = next((i for i, l in enumerate(lines) if l.strip()), 0)
    if len(marks) >= 2 and marks[0] == first:
        parts = []
        for a, b in zip(marks, marks[1:] + [len(lines)]):
            parts.append((lines[a].strip().lstrip('/').strip(), '\n'.join(lines[a + 1:b]).strip('\n') + '\n'))
        return parts if all(len(re.findall(main_rx, t)) == 1 for _, t in parts) else None
    mains = [l for l in lines if re.search(main_rx, l)]
    rest = [l for l in lines if not re.search(main_rx, l) and l.strip() and not l.strip().startswith('//')]
    if all(l.count('{') == l.count('}') > 0 for l in mains) and all(re.match(r'\s*#\s*(include|define)\b', l) for l in rest):
        return [(None, '\n'.join(rest + [l]) + '\n') for l in mains]
    return None


def section_key(label):
    l = re.sub(r'[`*_]', '', label).strip().lower()
    l = re.sub(r'^\d+[.)]\s*', '', l)
    for k, rx in SECTION_KEYS:
        if re.search(rx, l): return k
    return 'other'


LABEL_RE = re.compile(r'^\s{0,3}(?:[-*]\s+)?(?:\*\*(?P<b>[^*\n]{1,90}?)\*\*|__(?P<u>[^_\n]{1,90}?)__)(?P<rest>.*)$')
HEAD_RE = re.compile(r'^\s{0,3}#{1,6}\s+(?P<h>.+?)\s*#*\s*$')
FENCE_RE = re.compile(r'^(?P<ind>\s*)(?:>\s?)?(?P<f>`{3,}|~{3,})\s*(?P<lang>[^\s`{]*)[^`]*$')


def parse_blocks(body):
    """Splits a Markdown body into prose lines and code blocks; every block knows the label above it."""
    body = body.replace('\r\n', '\n').replace('\r', '\n')
    body = re.sub(r'<!--.*?-->', '', body, flags=re.S)
    lines = body.split('\n')
    has_fence = any(FENCE_RE.match(l) for l in lines)
    out = []; sec = ''; label = ''; i = 0; last_prose = ''; unclosed = False; hid = 0; nout = 0; hnum = False
    while i < len(lines):
        for b in out[nout:]: b.hid = hid; b.hnum = hnum
        nout = len(out)
        l = lines[i]
        m = FENCE_RE.match(l)
        if m:
            f = m['f']; ind = len(m['ind']); lang = m['lang'].lower().strip(); buf = []; j = i + 1; closed = False
            while j < len(lines):
                c = lines[j]
                if re.match(r'^\s*(?:>\s?)?' + re.escape(f[0]) + '{' + str(len(f)) + r',}\s*$', c): closed = True; break
                buf.append(c[ind:] if c[:ind].strip() == '' else c.lstrip()); j += 1
            if not closed: unclosed = True
            out.append(Block('code', '\n'.join(buf) + '\n', lang, sec, label, last_prose, i))
            i = j + 1; continue
        under_label = bool(out) and out[-1].kind == 'label' and not out[-1].text
        if (not has_fence or under_label) and re.match(r'^(?: {4}|\t)\S', l) and (i == 0 or lines[i - 1].strip() == ''):
            buf = []; j = i
            while j < len(lines) and (re.match(r'^(?: {4}|\t)', lines[j]) or (lines[j].strip() == '' and j + 1 < len(lines) and re.match(r'^(?: {4}|\t)', lines[j + 1]))):
                buf.append(re.sub(r'^(?: {4}|\t)', '', lines[j])); j += 1
            out.append(Block('code', '\n'.join(buf) + '\n', '', sec, label, last_prose, i, True))
            i = j; continue
        h = HEAD_RE.match(l); b = LABEL_RE.match(l)
        if h: hid += 1; hnum = bool(re.match(r'(?i)^\s*(?:(?:case|item|bug|issue|part|problem|repro|example|test)\s*)?#?\d+\s*(?:[.):—–-]|$)', re.sub(r'[`*_]', '', h['h'])))
        if h or b:
            lab = h['h'] if h else (b['b'] or b['u'])
            rest = '' if h else b['rest']
            k = section_key(lab)
            # a bold phrase in the middle of running text is no label: the rest must be short or begin like a label
            if h or k != 'other' or re.match(r'^\s*(?:[:(]|$)', rest) or lab.rstrip().endswith(':'):
                sec = k; label = lab.strip().rstrip(':').strip()
                out.append(Block('label', rest.strip(), '', sec, label, '', i))
                if lab.strip() or rest.strip(): last_prose = l
                i += 1; continue
        if l.strip():
            out.append(Block('prose', l, '', sec, label, '', i)); last_prose = l
        i += 1
    for b in out[nout:]: b.hid = hid; b.hnum = hnum
    return out, unclosed


def looks_like_c(t):
    return bool(re.search(r'^\s*#\s*(include|define|pragma|if)\b|\bint\s+main\s*\(|\b(struct|class|template|namespace|typedef|constexpr|static|extern|void|enum)\b[^\n]*[;{]', t, re.M))


def looks_like_diag(t):
    return bool(re.search(r'error:|warning:|internal compiler error|^\s*\d+\s*[│|]|Segmentation|signal \d+|^\s*\^', t, re.M))


def classify(b):
    """code / command / output / other for a code block"""
    t = b.text; lang = b.lang
    lines = [x for x in t.split('\n') if x.strip()]
    has_cmd = any(FTLC_CMD.match(x) or re.search(r'(?:&&|;)\s*ftlc\s+\S', x) for x in lines)
    if lang in CODE_LANGS: return 'code'
    if lang in ASM_LANGS:
        # an assembly file of the example, not a piece of disassembly shown as the result
        n = name_from_code(t)
        if n and re.search(r'\.[sS]$', n): return 'code'
        return 'code' if b.section not in ('got', 'expected', 'both') and re.search(r'^\s*\.(globl|global|text|section|data)\b', t, re.M) else 'other'
    if lang in SHELL_LANGS:
        return 'command' if has_cmd else 'shell'
    if lang in TEXT_LANGS:
        if has_cmd and not looks_like_diag(t) and len(lines) <= 12 and not looks_like_c(t): return 'command'
        if has_cmd and b.section == 'command': return 'command'
        if lines and FTLC_CMD.match(lines[0]) and not looks_like_c(t) and len(lines) <= 12: return 'command'   # diagnostics only in trailing comments
        if b.section in ('expected', 'got', 'both'): return 'output'
        if looks_like_diag(t) and not re.search(r'^\s*#\s*include', t, re.M): return 'output'
        if looks_like_c(t): return 'code'
        return 'output'
    if lang in ('python', 'py'): return 'python'
    return 'other'


NAME_LINE = re.compile(r'^[ \t]*(?://+|/\*+|#)[ \t]*(?:file(?:name)?[ \t]*[:=][ \t]*)?`?((?:[\w+-]+/)*[\w+-][\w.+-]*\.(?:' + SRC_EXT + '|' + HDR_EXT + r'|py|sh|txt))`?[ \t]*(?:[:(—-].*|\*/[ \t]*)?$', re.M)


def name_from_code(t):
    first = t.lstrip('\n').split('\n', 1)[0]
    m = NAME_LINE.match(first)
    return m[1] if m else None


def drop_name_line(t):
    # the comment line that names a file is not part of the file: the positions in the reports show this
    t2 = t.lstrip('\n')
    return t2.split('\n', 1)[1] if '\n' in t2 else ''


def split_named(t):
    """one block that holds several files, each begun by a comment line with its name -> [(name, text)]"""
    ms = [m for m in NAME_LINE.finditer(t) if not m.group(0).lstrip().startswith('#') or re.match(r'^[ \t]*#[ \t]*[\w./+-]+\.(py|sh|txt)', m.group(0))]
    ms = [m for m in ms if not re.match(r'^[ \t]*#[ \t]*(include|define|if|pragma)', m.group(0))]
    if len(ms) < 2 or t[:ms[0].start()].strip(): return None
    out = []
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(t)
        out.append((m[1], t[m.end():end][1:] if t[m.end():end].startswith('\n') else t[m.end():end]))
    return out if len({n for n, _ in out}) == len(out) else None


def name_from_pre(pre, label):
    """a file name in the line just above the block: `repro.cpp`, ### int1.cpp, **Source** (`x.cpp`), Save this as `a.c`"""
    for s in (pre, label):
        if not s: continue
        s2 = s.strip()
        if len(s2) > 160: continue
        names = FILE_RE.findall(re.sub(r'<[\w./+-]+>', ' ', s2))     # `<elf.h>` in a heading is a system header, not the block's name
        names = [n for n in names if re.search(r'\.(?:' + SRC_EXT + '|' + HDR_EXT + r'|py)$', n)]
        if len(names) == 1 and not FTLC_CMD.match(s2) and 'ftlc ' not in s2: return names[0]
    return None


def split_commands(text):
    """shell text -> list of steps. A simple command becomes {'argv': [...]}; a part with pipes, redirections,
    variables or other shell syntax is kept whole as one 'complex' step that a shell has to run."""
    steps = []
    text = re.sub(r'\\\n\s*', ' ', text)
    lines = text.split('\n')
    # a block with shell functions, or loops and groups that span lines, is one script for a shell
    if any(re.search(r'^\s*\w+\s*\(\)\s*\{|(?:^|[\s;])(?:do|then|else)\s*$|^\s*[({]\s*$|^\s*set -[eux]+\b', l) for l in lines):
        return [{'argv': None, 'raw': text.strip(), 'join': 'nl', 'complex': True, 'script': True}]
    # a transcript (`$ command` lines followed by what they printed): only the prompt lines are commands
    prompted = sum(1 for l in lines if re.match(r'^\s*\$\s+\S', l))
    if prompted and prompted < sum(1 for l in lines if l.strip() and not l.strip().startswith('#')):
        lines = [l for l in lines if re.match(r'^\s*\$\s+\S', l)]
    i = 0
    while i < len(lines):
        raw = lines[i].strip(); i += 1
        if not raw or raw.startswith('#'): continue
        raw = re.sub(r'^(?:\$|%|>)\s+', '', raw)
        hd = re.search(r'<<-?\s*([\'"]?)([A-Za-z_]\w*)\1', raw)
        if hd:
            # a here-document: the lines up to the end word belong to this command; a shell runs it as a whole
            buf = [raw]
            while i < len(lines):
                buf.append(lines[i]); i += 1
                if buf[-1].strip() == hd[2]: break
            steps.append({'argv': None, 'raw': '\n'.join(buf), 'join': 'nl', 'complex': True}); continue
        if re.search(r'\bfor\b.*\bdo\b|\bwhile\b.*\bdo\b|\bif\b.*\bthen\b|^\s*(do|done|fi|then|else)\b', raw):
            steps.append({'argv': None, 'raw': raw, 'join': 'nl', 'complex': True}); continue
        try:
            lx = shlex.shlex(raw, posix=False, punctuation_chars='&|;<>()'); lx.whitespace_split = True; lx.commenters = '#'
            toks = list(lx)
        except ValueError:
            steps.append({'argv': None, 'raw': raw, 'join': 'nl', 'complex': True}); continue
        seg = []; join = 'nl'; depth = 0
        for t in toks + [None]:
            if t is not None and set(t) <= set('&|;<>()'): depth += t.count('(') - t.count(')')
            if t is None or (t in ('&&', ';') and depth <= 0):       # not inside ( ... ): a group is one step
                if seg:
                    txt = ' '.join(seg)
                    shellish = any(x and set(x) <= set('&|;<>()') for x in seg) or bool(re.search(r'[$`*?~]', re.sub(r'echo \$\?', '', txt)))
                    if seg[0] == 'echo' and '$?' in txt and not any(x and set(x) <= set('&|;<>()') for x in seg):
                        steps.append({'argv': ['echo', '$?'], 'raw': 'echo $?', 'join': join, 'complex': False})     # prints the exit status: the run step records it
                    elif shellish: steps.append({'argv': None, 'raw': txt, 'join': join, 'complex': True})
                    else:
                        try: argv = shlex.split(txt)
                        except ValueError: argv = None
                        if argv: steps.append({'argv': argv, 'raw': ' '.join(shlex.quote(x) for x in argv), 'join': join, 'complex': False})
                        elif argv is None: steps.append({'argv': None, 'raw': txt, 'join': join, 'complex': True})
                seg = []; join = t or 'nl'
            else: seg.append(t)
    return steps


REF_COMPILERS = {'gcc', 'g++', 'clang', 'clang++', 'cc', 'c++', 'cl', 'clang-cl'}


def strip_prefix(a, env=None):
    """drops `VAR=x`, env, time and `timeout 4s` in front of a command; VAR=x goes to env when given"""
    a = list(a)
    while a:
        if re.match(r'^[A-Za-z_]\w*=', a[0]):
            if env is not None and not a[0].startswith(('PATH=', 'LD_')): k, v = a[0].split('=', 1); env[k] = v
            a = a[1:]
        elif a[0] in ('env', 'time', 'command', 'exec', 'nice'): a = a[1:]
        elif a[0] == 'taskset' and len(a) > 3 and a[1] == '-c': a = a[3:]
        elif a[0] == 'timeout':
            a = a[1:]
            while a and a[0].startswith('-'): a = a[2:] if a[0] in ('-s', '-k') else a[1:]
            a = a[1:]
        else: break
    return a


def step_kind(s):
    if s['complex']:
        r = s['raw']
        if s.get('script'): return 'script'
        if re.fullmatch(r'cd\s+\S+', r): return 'cd'
        if re.fullmatch(r'export(\s+\w+=\S*)+', r): return 'export'
        if re.search(r'(^|[\s;&|(])ftlc\s', r): return 'compile-sh'
        if re.search(r'(^|[\s;&|(])\./\w', r): return 'run-sh'
        return 'aux-sh'
    a = list(s['argv'])
    a = strip_prefix(a)
    if not a: return 'skip'
    c = a[0]; base = c.rsplit('/', 1)[-1]
    if base in ('ftlc', 'ftlc.exe'):
        if len(a) > 1 and a[1] == 'run': return 'compile-run'
        if len(a) > 1 and a[1] in ('--version', 'help', 'upgrade', '--help', '-v'): return 'skip'
        return 'compile'
    if re.sub(r'-\d+$', '', base) in REF_COMPILERS: return 'refline'
    if c.startswith('./') or (c.startswith('/') is False and '/' in c and not base.startswith('-')): return 'run'
    if base == 'echo': return 'skip'
    if base in ('cd', 'export') and c == base: return base
    if base in ('cd', 'mkdir', 'cat', 'ar', 'ranlib', 'python3', 'python', 'printf', 'cp', 'rm', 'touch', 'ls', 'sh', 'bash', 'test', 'nm', 'objdump', 'size', 'file', 'strip', 'ld', 'make', 'cmake', 'ninja', 'diff', 'cmp', 'sleep', 'true', 'export', 'ulimit', 'valgrind', 'perf', 'hyperfine', 'readelf', 'head', 'wc', 'grep', 'for', 'do', 'done', 'if', 'then', 'fi', 'qemu-x86_64', 'wasmtime', 'node', 'lldb', 'gdb', 'strace', 'git', 'curl', 'wget', 'tar', 'chmod'): return 'aux:' + base
    return 'aux:?'


def versions_in(text):
    return [m for m in re.findall(r'(?<![\d.])(0\.[45]\.\d{1,2})(?![\d])', text or '')]


def find_version(blocks, body, title, created):
    sec_text = []
    for b in blocks:
        if b.section == 'version' and b.kind in ('label', 'prose'): sec_text.append(b.label + ' ' + b.text)
        if b.section == 'version' and b.kind == 'code' and len(b.text) < 300: sec_text.append(b.text)
    how = None; v = None
    for src, txt in (('version-section', '\n'.join(sec_text)), ('title', title), ('body', body)):
        m = re.search(r'(?i)ftlc[\s`*:]*(?:version[\s`*:]*)?v?(0\.[45]\.\d{1,2})(?!\d)', txt or '')
        vs = versions_in(txt)
        if m: v, how = m[1], src; break
        if vs and src == 'version-section': v, how = vs[0], src; break
    if not v:
        vs = versions_in(title) or versions_in(body)
        if vs: v, how = vs[0], 'first-mention'
    if not v:
        c = created[:19]
        cand = [x for x in VERSIONS if TAG_TIME[x] <= c]
        v, how = (cand[-1] if cand else VERSIONS[0]), 'inferred-from-date'
    allv = sorted(set(versions_in(title) + versions_in(body)), key=lambda x: [int(p) for p in x.split('.')])
    plat_txt = (' '.join(sec_text) or body[:600]) + ' ' + title + ' ' + ' '.join(b.text for b in blocks if b.kind == 'label' and b.section == 'command')
    plats = sorted(set(re.findall(r'(?i)\b(x64-linux|a64-linux|a64-macos|x64-macos|x64-windows|a64-windows|wasm32?(?:-wasi)?|rv64-linux|macos|windows|linux|arm64|aarch64|x86[-_]64|apple silicon|freebsd|android)\b', plat_txt)))
    return v, how, allv, [p.lower() for p in plats]


def norm(s):
    return re.sub(r'\s+', ' ', re.sub(r'[`*_]', '', s or '')).strip()


EXIT_RE = r'(?i)\bexit(?:s|ed)?(?:\s+(?:code|status|with|is|was|of|=|:|\*\*))*\s*\**\s*`?(-?\d{1,3})\b|\b(?:(?:program|main|it|executable|binary|and)\s+returns?|exit code is|exit status is)\s*(?:=|:)?\s*\**`?(-?\d{1,3})`?\**\b'


def exit_in(t):
    m = re.search(EXIT_RE, t or '')
    if m: return int(m[1] if m[1] is not None else m[2])
    return None


def first_error_line(t):
    for l in (t or '').split('\n'):
        if re.search(r'internal compiler error|\berror\b[: ]|fatal|Segmentation fault|signal \d+|undefined (reference|symbol)|multiple definition|Aborted|terminate called', l): return l.strip()
    return None


def msg_core(l):
    """the message text of an error line without the position and without ANSI colours"""
    l = re.sub('\x1b\\[[0-9;]*m', '', l or '')
    l = re.sub(r'^.*?\b(?:fatal error|error|internal compiler error)\b:?\s*', '', l)
    return norm(l)[:160]


def lead_value(raw):
    """a value at the very start of an Expected/Got text: `2`, as with GCC ... -> '2'"""
    t = re.sub(r'(?i)^\s*:?\s*', '', raw or '')
    # "Should print `13 8`", "Prints `12 8`", "It exits with 3"
    t = re.sub(r'(?i)^(?:(?:it|the program|this|ftlc)\s+)?(?:should\s+|must\s+|will\s+)?(?:print|output|return|give|exit with|exit|show|yield)s?\s+(?:status\s+|code\s+)?(?=`|-?\d)', '', t)
    # "GCC 12.2.0/glibc: `1 0 / 1 0`. ..."
    t = re.sub(r'(?i)^(?:with\s+)?(?:gcc|g\+\+|clang(?:\+\+)?|glibc|musl|libstdc\+\+|libc\+\+|the reference|both)\b[^:`\n]{0,60}(?::|\bprints?\b|\bgives?\b|\boutputs?\b|\breturns?\b)\s*(?=`)', '', t)
    m = re.match(r'^`([^`\n]{1,80})`\s*(?:[,.;:(]|$|\band\b|as\b|on\b|at\b|with\b|from\b|for\b|in\b|both\b|twice\b|each\b)', t) or re.match(r'^(-?\d+(?:\s+-?\d+)*)\s*(?:[,.;:(]|$)', t)
    return m[1].strip() if m else None


def parse_claim(blocks, title):
    exp_txt = []; got_txt = []; exp_out = None; got_out = None; tables = []
    prev_kind = None; prev_text = ''; n_prose = 0; seen_code = False
    for b in blocks:
        if b.kind in ('label', 'prose'):
            if b.section == 'expected': exp_txt.append((b.label if b.kind == 'label' else '') + ' ' + b.text)
            if b.section == 'got': got_txt.append((b.label if b.kind == 'label' else '') + ' ' + b.text)
            if b.kind == 'prose' and b.text.lstrip().startswith('|'): tables.append(b.text)
        elif b.kind == 'code' and classify(b) == 'output':
            direct = prev_kind == 'label' or (prev_kind == 'prose' and n_prose <= 1 and (prev_text.rstrip().endswith(':') or len(prev_text) < 90))
            if b.section == 'expected' and exp_out is None and direct and not seen_code: exp_out = b.text
            if b.section == 'got' and got_out is None and direct and not seen_code: got_out = b.text
        if b.kind == 'label': n_prose = 0; seen_code = False
        elif b.kind == 'prose': n_prose += 1
        elif b.kind == 'code': seen_code = True
        prev_kind = b.kind; prev_text = b.text
    # the label words themselves say nothing: drop them
    def body_of(parts):
        t = ' '.join(parts)
        t = re.sub(r'(?i)^\s*(expected|got|observed|actual)( behaviou?r| output| result)?\b', '', t.strip())
        return t
    et = norm(body_of(exp_txt)); gt = norm(body_of(got_txt))
    claim = {'expected_text': et[:300], 'got_text': gt[:300],
             'expected_output': exp_out[:2000] if exp_out else None, 'got_output': got_out[:2000] if got_out else None}
    tl = title.lower()
    # table rows: | ftlc ... | ... | and | gcc ... | ... |
    frow = [r for r in tables if re.match(r'^\s*\|\s*\**\s*`?ftlc', r, re.I)]
    grow = [r for r in tables if re.match(r'^\s*\|\s*\**\s*`?(gcc|g\+\+|clang|reference|expected)', r, re.I)]
    def cells(r): return [norm(c) for c in r.strip().strip('|').split('|')]
    tab = None
    if frow and grow:
        f = cells(frow[0]); g = cells(grow[0])
        def acc(c):
            c = c.lower()
            if re.match(r'^(0\b|exit 0|accept|compiles|ok\b|cc=0|rc=0|success)', c): return True
            if re.match(r'^([1-9]\d*\b|reject|compile rejected|error|compile error|cc=[1-9]|rc=[1-9]|fail|ice)', c): return False
            return None
        hdr = ''; fi = tables.index(frow[0])
        for j in range(fi - 1, 0, -1):
            if re.match(r'^\s*\|[\s:|-]+\|?\s*$', tables[j]): hdr = tables[j - 1]; break
        about_compile = bool(re.search(r'(?i)\bcompile\b|\bcc\b|\brc\b|accept|reject', hdr + f[1] + g[1])) if len(f) > 1 and len(g) > 1 else False
        if len(f) > 1 and len(g) > 1 and about_compile:
            fa, ga = acc(f[1]), acc(g[1])
            tab = {'ftlc': f[1:4], 'ref': g[1:4], 'ftlc_accepts': fa, 'ref_accepts': ga}
    claim['table'] = tab
    # --- what was got
    gt_all = gt
    gt = re.split(r'(?<=[.!?])\s+(?=[A-Z`\[(])', gt, maxsplit=1)[0] if gt else gt
    raw = {'expected': [], 'got': []}
    for b in blocks:
        if b.kind in ('label', 'prose') and b.section in raw: raw[b.section].append(b.text)
    first = lambda xs: next((x for x in xs if x.strip()), '')        # the first line of the section
    lead_g = lead_value(' '.join(raw['got'])) or lead_value(first(raw['got'])); lead_e = lead_value(' '.join(raw['expected'])) or lead_value(first(raw['expected']))
    claim['got_value'] = lead_g; claim['expected_value'] = lead_e
    if got_out and re.fullmatch(r'(?i)\(?\s*(?:compiles[;,.]?\s*)?(?:and\s+)?exit(?:s|ed)?(?:\s+(?:code|status|with))*\s*:?\s*-?\d{1,3}\s*\)?\.?', got_out.strip()):
        gt = (gt + ' ' + got_out.strip()).strip(); got_out = None; claim['got_output'] = None
    gsrc = (gt + ' ' + (got_out or '')).strip()
    gk = None; gx = None
    ice_rx = r'(?i)internal compiler error|\bICE\b|compiler (crash|segfault|abort|hang)|ftlc (itself )?(crashes|segfaults|aborts|dies|is killed)|signal 11|signal 6|SIGSEGV in (the )?compiler'
    if re.search(ice_rx, gsrc) or (not gsrc and re.search(ice_rx, title)) or re.search(r'(?i)^(ice\b|internal compiler error|.*\bftlc\b.*\bcrashes\b)', title) and not re.search(r'(?i)\berror:', gsrc):
        gk = 'ice'
    elif got_out and re.search(r'\berror\b:|: error|undefined (reference|symbol)|multiple definition|\d+ errors?\b', got_out):
        gk = 'compile_error'
    elif not (lead_g is not None and lead_e is not None) and re.search(r'(?i)\b(compiles?|accepted|accepts|no (error|message|diagnostic|warning)|without (a |any )?(error|diagnostic|message)|silently|exit code 0|exits? 0)\b', gt) and (re.search(r'(?i)\b(an? error|errors?|rejected|reject|ill-formed|diagnos\w+|not compile|must fail|refuse\w*)\b', et) or re.search(r'(?i)\b(gcc|g\+\+|clang\w*|reference|both)\b[^.]*\b(errors?|rejects?|diagnos\w+)\b', gt_all)):
        gk = 'accepts'
    elif got_out:
        gk = 'run_output'
    elif lead_g is not None and re.search(r'(?i)\berror\b|undeclared|undefined|cannot |no matching|not found|ambiguous|expected ', lead_g):
        gk = 'compile_error'
    elif lead_g is not None and (lead_e is not None or not gt[len(lead_g):].strip(' `.,')):
        gk = 'run_output_inline'
    elif re.search(r'(?i)(^|[^-\w])error:|\b(rejects?|rejected|does not compile|fails to compile|compile error|compilation (fails|error)|cannot compile|link(er)? error|undefined (reference|symbol)|not an option|(ftlc|the compiler) (reports|says|complains|stops|fails|errors))\b', gt):
        gk = 'compile_error'
    elif tab and tab['ftlc_accepts'] is True and tab['ref_accepts'] is False:
        gk = 'accepts'
    elif tab and tab['ftlc_accepts'] is False and tab['ref_accepts'] is True:
        gk = 'compile_error'
    elif re.search(r'(?i)\b(crash\w*|segfault\w*|SIGSEGV|SIGBUS|SIGABRT|abort\w*|double free|hangs?|infinite loop|never (returns|finishes|terminates)|stack overflow|terminate called)\b', gt):
        gk = 'run_crash'
    elif exit_in(gt) is not None:
        gk = 'run_exit'; gx = exit_in(gt)
    elif got_out:
        gk = 'run_output'
    elif not gt and not got_out:
        t = tl
        m1 = re.search(r'\b(rejects?|rejected|is rejected|does not compile|fails to compile|error:|undeclared|missing|not found|ambiguous|cannot)\b', t)
        m2 = re.search(r'\b(accepts?|accepted|is accepted|not diagnosed|no diagnostic|silently|admits?|allows?|leaks?)\b', t)
        if m1 and (not m2 or m1.start() < m2.start()): gk = 'compile_error?'
        elif m2: gk = 'accepts?'
        elif re.search(r'wrong code|miscompil|wrong result|wrong value|returns? wrong|incorrect', t): gk = 'run_wrong?'
    claim['got_kind'] = gk or 'unknown'; claim['got_exit'] = gx
    claim['got_error'] = msg_core(first_error_line(got_out or '') or first_error_line(gt) or '') or None
    # --- what was expected
    ek = None; ex = None
    if re.search(r'(?i)\b(an? (compile[- ])?error|is rejected|be rejected|rejected|reject|ill-formed|a diagnostic|diagnosed|must fail|should fail|not compile|refuse\w*)\b', et) and not re.search(r'(?i)\b(no|without|not an?) (error|diagnostic)', et):
        ek = 'reject'
    elif exp_out:
        ek = 'output'
    elif exit_in(et) is not None:
        ek = 'exit'; ex = exit_in(et)
    elif re.search(r'(?i)\b(compiles?|builds?|accepted|accepts?|links?|no error|is valid|well-formed)\b', et):
        ek = 'builds'
    elif lead_e is not None and re.search(r'(?i)\berror\b', lead_e):
        ek = 'reject'
    elif lead_e is not None:
        ek = 'output_inline'
    elif tab and tab['ref_accepts'] is False: ek = 'reject'
    elif tab and tab['ref_accepts'] is True: ek = 'builds'
    if ek is None and claim['got_kind'] == 'accepts': ek = 'reject'      # not for `accepts?`, which is a guess from title words
    if ek is None and claim['got_kind'] in ('compile_error', 'compile_error?', 'ice'): ek = 'builds'
    claim['expected_kind'] = ek or 'unknown'; claim['expected_exit'] = ex
    return claim


def issue_kind(title, body, plats, steps_kinds, claim):
    """kinds that an outcome comparison cannot judge; a list (an issue can have several)"""
    t = title.lower(); k = []
    tb = t + ' ' + (claim.get('got_text') or '').lower() + ' ' + (claim.get('expected_text') or '').lower()
    if re.search(r'\b\d+(?:\.\d+)?\s*(?:x|×|times)\s+(?:slower|faster|as slow|as fast)|\b\d+(?:\.\d+)?(?:-\d+(?:\.\d+)?)?x\s+slower|\bslower than\b|\bslow\b|\bperformance\b(?! (?:counter|event|monitor))|\bstays scalar\b|not vectori[sz]ed|\bthroughput\b|\bspeed\b|\bregress\w* in (run|compile) ?time|\bquadratic\b|\bbuild time\b|\bslowdown\b|\bcodegen\b.*\b(slow|missed)|missed optimi[sz]ation|\bis refused at\b|\d\s*ms\b.*\bvs\b|\d\s*seconds?\b.*\bvs\b|\bs vs \d', tb) or re.search(r'(?<!at )(?<!a )\bcompile[- ]time\b(?! (?:constant|error|evaluat|check|assert|value|known))', t):
        k.append('speed')
    elif (re.search(r'\bscalar\b|\bvectori[sz]|\bunroll|\bbenchmark|\bredundant (load|store|move|copy|spill)|\bspills?\b|\bslow path\b|\bslower\b|\bslows\b|\bcostly\b|generated again|never reused|\bemulation\b', t)
          and not re.search(r'wrong code|miscompil|wrong (result|value|output)|incorrect|\braises?\b|crash|segfault|\berror\b|\breject|\bredirect|\blookup\b|\bice\b', t)) or (
            re.search(r'\b\d+(?:\.\d+)?\s*(?:ms|ns|us|µs)\b', body[:900]) and re.search(r'(?i)\b(faster|slower|speed|speedup|median|timings?|benchmark|throughput)\b', body[:900])):
        k.append('speed')          # the report measures time, or is about how the code is generated
    if re.search(r'\bmemory (use|usage|growth|footprint)|\brss\b|\bpeak memory|\bleaks? memory|out of memory|\bgb of (ram|memory)|\bmb of (ram|memory)|never returned to|\bfootprint\b', tb):
        k.append('memory')
    lin = any(p in ('x64-linux', 'linux', 'x86_64', 'x86-64') for p in plats)
    # ftlc's own target names decide before loose words ("... not yet tested like x86-64 Linux" is part of a banner)
    exact = [p for p in plats if re.fullmatch(r'(x64|a64|rv64)-(linux|macos|windows)|wasm32(-wasi)?', p)]
    if exact: lin = 'x64-linux' in exact
    oth = [p for p in plats if p in ('a64-macos', 'x64-macos', 'x64-windows', 'a64-windows', 'macos', 'windows', 'wasm', 'wasm32', 'wasm32-wasi', 'a64-linux', 'arm64', 'aarch64', 'apple silicon', 'rv64-linux', 'freebsd', 'android')]
    if oth and not lin: k.append('other-platform')
    if re.search(r'^(support|add|implement|feature request|request|proposal|please|allow|consider|rfc)\b|\bfeature request\b|\bwould be nice\b|\benhancement\b', t) or re.search(r'(?i)\bthis is a feature request\b|\bthe request is for\b|^\s*\**feature request', body, re.M):
        k.append('feature-request')
    return k


NETWORK_RX = re.compile(r'(?m)^\s*(?:\$\s+)?(?:git\s+(?:clone|fetch|submodule)|curl\b|wget\b|pixi\b|pip3?\s+install|apt(?:-get)?\b|brew\b|conda\b|docker\b|unzip\b|tar\s+-?x|cmake\b|ninja\b|make\b|meson\b|\./configure\b|bazel\b|cargo\b|npm\b)')


def build_steps(cmd_text):
    steps = split_commands(cmd_text)
    prev = None
    for s in steps:
        s['kind'] = step_kind(s)
        # `g++ x.cpp -o x && ./x`: the run belongs to the reporter's own reference line
        if prev in ('refline', 'refline-run') and s['join'] == '&&' and s['kind'] in ('run', 'skip'): s['kind'] = 'refline-run'
        prev = s['kind']
    return steps


def wanted_sources(steps):
    want = []
    for s in steps:
        if s['kind'] in ('compile', 'compile-run'):
            prev = ''
            for a in s['argv']:
                if re.search(r'\.(?:' + SRC_EXT + r')$', a) and not a.startswith('-') and prev != '-o' and a not in want: want.append(a)
                prev = a
        elif s['kind'] in ('compile-sh', 'script'):
            if re.search(r'<<|>\s*[\w./-]+\.(?:' + SRC_EXT + r')\b', s['raw']) and s['kind'] == 'compile-sh': continue
            for l in s['raw'].split('\n'):
                if not re.search(r'(^|[\s;&|(])ftlc\s', l): continue
                for a in re.findall(r'(?<![\w*?$/{}"-])[\w./+-]+\.(?:' + SRC_EXT + r')\b(?![*?])', re.sub(r'-o\s+\S+', '', l)):
                    if a not in want: want.append(a)
    return want


def is_src(n): return bool(re.search(r'\.(?:' + SRC_EXT + r')$', n))


def ext_ok(name, b):
    isc = name.endswith('.c'); isasm = name.endswith(('.s', '.S'))
    if b.lang in ASM_LANGS: return isasm
    if isasm: return False
    if b.lang == 'c': return isc
    if b.lang in ('cpp', 'c++', 'cc', 'cxx'): return not isc
    return True


def match_files(code_blocks, steps, script_files, cmd_hid=None):
    """names the blocks for one command. Returns (list of file dicts, notes) or (None, reason)"""
    notes = []
    named = dict(script_files); unnamed = []; order = []
    for b in code_blocks:
        parts = split_named(b.text)
        if parts:
            for n, t in parts:
                if n not in named: named[n] = t; order.append(n)
            continue
        n1 = name_from_code(b.text); n = n1 or name_from_pre(b.pre, b.label)
        if n and n not in named: named[n] = drop_name_line(b.text) if n1 else b.text; order.append(n)
        else: unnamed.append(b)
    want = wanted_sources(steps)
    need = [w for w in want if w not in named and w.rsplit('/', 1)[-1] not in named]
    if need:
        # a block may carry a title that looks like a file name while the command uses another name:
        # then the title is no name
        stray = [n for n in order if is_src(n) and n not in want]
        if stray and len(stray) + len(unnamed) >= len(need):
            for n in stray:
                unnamed.append(Block('code', named.pop(n), 'c' if n.endswith('.c') else 'cpp')); notes.append('block-title-is-not-the-file-name')
    kinds = [s['kind'] for s in steps]
    if len(unnamed) == len(need):
        files = dict(named); pool = list(unnamed)
        for w in need:
            asm = w.endswith(('.s', '.S'))
            pick = next((b for b in pool if ext_ok(w, b)), None) or next((b for b in pool if (b.lang in ASM_LANGS) == asm), None)
            if pick is None: return None, 'cannot-match-blocks-to-file-names'
            pool.remove(pick); files[w] = pick.text
        return [files], notes
    if len(need) == 1 and len(unnamed) > 1:
        # an issue with several numbered parts, the command under one of them: it belongs to the blocks of that part
        here = [b for b in unnamed if b.hid == cmd_hid]
        if cmd_hid is not None and here and len(here) < len(unnamed):
            notes.append(f'{len(unnamed) - len(here)}-unnamed-block(s)-not-used'); unnamed = here
            if len(unnamed) == 1:
                files = dict(named); files[need[0]] = unnamed[0].text
                return [files], notes
        cs = []
        for b in unnamed:
            if (b.lang in ASM_LANGS) != need[0].endswith(('.s', '.S')): continue
            files = dict(named); files[need[0]] = b.text; cs.append(files)
        if not cs: return None, 'cannot-match-blocks-to-file-names'
        return cs, notes + (['multi-case'] if len(cs) > 1 else [])
    if len(need) == 0 and unnamed:
        return [dict(named)], notes + [f'{len(unnamed)}-unnamed-block(s)-not-used']
    if not unnamed and need:
        if any(k in ('aux:python3', 'aux:python', 'aux:sh', 'aux:bash', 'aux-sh', 'script', 'compile-sh') for k in kinds) and (script_files or any(k in ('aux-sh', 'script', 'compile-sh') for k in kinds)):
            return [dict(named)], notes + ['sources-made-by-a-script-step']
        return None, 'command-names-a-file-the-body-does-not-give'
    return None, 'cannot-match-blocks-to-file-names'


def load_issues(path):
    """reads a snapshot written by fetch.py -> {number: issue}, with the field names this file uses"""
    out = {}
    for l in open(path):
        j = json.loads(l)
        login = (j.get('author') or {}).get('login')
        out[j['number']] = {
            'number': j['number'], 'title': j.get('title') or '', 'body': j.get('body') or '', 'state': j['state'].lower(),
            'state_reason': (j.get('stateReason') or '').lower() or None, 'created_at': j['createdAt'], 'closed_at': j.get('closedAt'),
            'login': login,
            'comments': [{'login': (c.get('author') or {}).get('login'), 'created_at': c['createdAt'], 'body': c.get('body') or ''} for c in j.get('comments', [])],
            'events': [{'type': e['__typename'], 'at': e['createdAt'], 'login': (e.get('actor') or {}).get('login')} for e in j.get('events', [])]}
    return out


def place_files(case):
    """a command that names a source by a path (`ftlc /tmp/t/a.c`, `ftlc src/a.c`) while the block is called `a.c`:
    the file goes where the command expects it, and the headers that came without a folder go with it"""
    files = case['files']; want = wanted_sources(case['steps']); moved = None
    for w in want:
        base = w.rsplit('/', 1)[-1]
        if w not in files and '/' in w and base in files and sum(1 for x in want if x.rsplit('/', 1)[-1] == base) == 1:
            files[w] = files.pop(base); moved = w.rsplit('/', 1)[0]
    if moved and not any(s['kind'] == 'cd' for s in case['steps']):
        for n in [n for n in files if '/' not in n and not is_src(n)]: files[moved + '/' + n] = files.pop(n)


def safe_name(n):
    if n.startswith('/tmp/'): n = n[5:]
    return bool(n) and not n.startswith(('/', '.', '~')) and '..' not in n.split('/') and '$' not in n


def extract(issue):
    body = issue.get('body') or ''; title = issue.get('title') or ''
    r = {'number': issue['number'], 'ok': False, 'fail': None, 'notes': []}
    blocks, unclosed = parse_blocks(body)
    if unclosed: r['notes'].append('unclosed-fence')
    v, how, allv, plats = find_version(blocks, body, title, issue['created_at'])
    r.update(version=v, version_how=how, versions_mentioned=allv, platforms=plats)
    claim = parse_claim(blocks, title); r['claim'] = claim
    code = []; cmds = []; scripts = {}; loose_scripts = []
    for b in blocks:
        if b.kind != 'code': continue
        c = classify(b)
        if c == 'code': code.append(b)
        elif c == 'command': cmds.append(b)
        elif c in ('python', 'shell'):
            n = name_from_code(b.text) or name_from_pre(b.pre, '')
            m = re.match(r'^[ \t]*#[ \t]*([\w+-]+\.(?:py|sh))\b', b.text.lstrip('\n'))
            if not n and m: n = m[1]
            if n and re.search(r'\.(py|sh)$', n): scripts[n] = b.text
            elif c == 'python': loose_scripts.append(b)
    # a script block without a name belongs to the `python3 NAME.py` of the command, when there is exactly one of each
    called = []
    for b in cmds:
        for m in re.finditer(r'\bpython3?\s+([\w./+-]+\.py)\b', b.text):
            if m[1] not in called: called.append(m[1])
    free = [n for n in called if n not in scripts]
    if len(free) == 1 and len(loose_scripts) == 1: scripts[free[0]] = loose_scripts[0].text
    r['n_code_blocks'] = len(code); r['n_command_blocks'] = len(cmds)
    r['kinds'] = issue_kind(title, body, plats, [], claim)
    if not code and not scripts:
        r['fail'] = 'no-example' if not cmds else 'no-source-in-body'
        if cmds and NETWORK_RX.search('\n'.join(b.text for b in cmds)): r['fail'] = 'needs-outside-sources-or-tools'
        if r['fail'] == 'no-source-in-body' and any(re.search(r'<<|>\s*[\w./-]+\.(?:' + SRC_EXT + r')\b', b.text) for b in cmds): pass   # the command itself writes the sources
        else: return r
    has_src_sec = any(b.section == 'source' for b in code)
    prim = [b for b in code if b.section == 'source'] if has_src_sec else list(code)
    r['n_extra_code_blocks'] = len(code) - len(prim)
    # ---- the command
    cmd_text = None; origin = None
    in_sec = [b for b in cmds if b.section == 'command']
    cmd_block = in_sec[0] if in_sec else (cmds[0] if cmds else None)
    if cmd_block is not None: cmd_text = cmd_block.text; origin = 'fence'
    by_part = None
    if cmd_block is not None and cmd_block.hnum:
        # the issue is a list of numbered parts and the command stands in one of them
        ccmds = [b for b in cmds if b.hnum and any(k['kind'] in ('compile', 'compile-run', 'compile-sh') for k in build_steps(b.text))]
        parts = {b.hid for b in prim if b.hnum}
        if len({b.hid for b in ccmds}) >= 2 and all(any(c.hid == b.hid for c in prim) for b in ccmds):
            by_part = ccmds                      # every command has blocks in its own part: pair them part by part
        elif len(parts - {cmd_block.hid}) >= 2 and not any(b.hid == cmd_block.hid for b in prim):
            # its part has no source, the sources are in other parts: the command is not theirs
            cmd_text = None; cmd_block = None; r['notes'].append('command-belongs-to-one-numbered-part')
    if cmd_text is None:
        cands = []
        for b in blocks:
            if b.kind in ('label', 'prose'):
                txt = (b.label + ' ' if b.kind == 'label' else '') + b.text
                for m in re.finditer(r'`((?:[A-Z_]+=\S+\s+)*ftlc\s[^`\n]+)`', txt):
                    cands.append((0 if b.section == 'command' else 1, m[1]))
        cands = [c for c in cands if re.search(r'\.(?:' + SRC_EXT + r'|o|a)\b', c[1])]
        if cands:
            cands.sort(key=lambda c: c[0]); cmd_text = cands[0][1]; origin = 'inline'
    all_cmd_text = '\n'.join(b.text for b in cmds) if cmds else (cmd_text or '')
    if (NETWORK_RX.search(all_cmd_text) and (cmd_text is None or NETWORK_RX.search(cmd_text))) or (cmd_text and '/path/to/' in cmd_text):
        r['fail'] = 'needs-outside-sources-or-tools'; return r
    cases = []
    if cmd_text is None:
        # no command: flags named in the text, or nothing at all
        flags = None
        for b in blocks:
            if b.kind in ('label', 'prose'):
                txt = (b.label + ': ' if b.kind == 'label' else '') + b.text
                m = re.search(r'(?i)\b(?:flags|standard|options|mode)\**\s*:?\**\s*:?\s*`(-[^`\n]+)`', txt) or re.search(r'`(-std=[^`\n]+)`', txt)
                if m: flags = m[1]; break
        origin = 'synthesized-from-flags' if flags else 'synthesized-default'
        if flags is None: flags = ''
        if not all(re.match(r'^-[\w=+.,/:-]+$', f) for f in flags.split()):
            r['fail'] = 'no-command'; return r
        if not prim: r['fail'] = 'no-command'; return r
        shared = {}; mains = []
        for b in prim:
            sp = split_programs(b.text) if b.lang not in ASM_LANGS else None
            if sp:
                for pn, pt in sp:
                    b2 = Block(b.kind, pt, b.lang, b.section, b.label, b.pre, b.line, b.indented); b2.hid, b2.hnum = b.hid, b.hnum
                    mains.append((pn, b2))
                if 'block-split-into-programs' not in r['notes']: r['notes'].append('block-split-into-programs')
                continue
            n = name_from_code(b.text) or name_from_pre(b.pre, b.label)
            if n and not is_src(n): shared[n] = b.text
            else: mains.append((n, b))
        if not mains: r['fail'] = 'no-command'; return r
        for n, b in mains:
            if b.lang in ASM_LANGS: continue
            cxx = b.lang in ('cpp', 'c++', 'cc', 'cxx') or (b.lang != 'c' and (bool(re.search(r'\b(template|namespace|std::|class |constexpr|#include <[a-z_]+>)', b.text)) or 'c++' in flags))
            fn = n or ('repro.cpp' if cxx else 'repro.c')
            # a piece of code without main() can only be compiled, not linked and run
            ct = (f'ftlc {flags} {fn} -o repro && ./repro' if re.search(r'\bmain\s*\(', b.text) else f'ftlc {flags} -c {fn} -o repro.o').replace('  ', ' ')
            files = dict(shared); files[fn] = drop_name_line(b.text) if name_from_code(b.text) else b.text
            cases.append({'files': files, 'command_text': ct, 'steps': build_steps(ct)})
        if not cases: r['fail'] = 'no-command'; return r
        if len(cases) > 1: r['notes'].append('multi-case')
    else:
        steps = build_steps(cmd_text)
        if not any(s['kind'] in ('compile', 'compile-run', 'compile-sh', 'script') for s in steps) or (steps[0]['kind'] == 'script' and not re.search(r'(^|[\s;&|(])ftlc\s', steps[0]['raw'])):
            r['fail'] = 'command-has-no-ftlc-step'; return r
        fl, notes = match_files(prim, steps, scripts, cmd_block.hid if cmd_block is not None else None)
        if by_part:
            got = []
            for cb in by_part:
                st = build_steps(cb.text)
                f2, n2 = match_files([b for b in prim if b.hid == cb.hid], st, scripts)
                if f2 is None: got = None; break
                for f in f2: got.append({'files': f, 'command_text': cb.text.strip(), 'steps': build_steps(cb.text)})
            if got: cases = got; r['notes'].append('several-commands-each-with-own-blocks'); notes = []; fl = True
        if fl is None and len(cmds) >= 2:
            # several commands, each with its own blocks: a command takes the blocks since the command before it,
            # or, when there are none, the blocks up to the next command
            pos = [b.line for b in cmds]; got = []
            for i, cb in enumerate(cmds):
                st = build_steps(cb.text)
                if not any(s['kind'] in ('compile', 'compile-run', 'compile-sh') for s in st): continue
                lo = pos[i - 1] if i else -1; hi = pos[i + 1] if i + 1 < len(cmds) else 10 ** 9
                before = [b for b in code if lo < b.line < cb.line]; after = [b for b in code if cb.line < b.line < hi]
                for grp in (before, after):
                    if not grp: continue
                    f2, n2 = match_files(grp, st, scripts)
                    if f2:
                        for f in f2: got.append({'files': f, 'command_text': cb.text.strip(), 'steps': build_steps(cb.text)})
                        break
            if got: cases = got; r['notes'].append('several-commands-each-with-own-blocks'); notes = []
        if not cases:
            if fl is None: r['fail'] = notes; r['command_text'] = cmd_text.strip(); return r
            cases = [{'files': f, 'command_text': cmd_text.strip(), 'steps': build_steps(cmd_text)} for f in fl]
        r['notes'] += notes if isinstance(notes, list) else []
    r['cmd_origin'] = origin
    miss = set()
    # a report about what the program does, with a command that only builds it: the run is added
    about_run = (claim['got_kind'] in ('run_crash', 'run_exit', 'run_output', 'run_output_inline', 'run_wrong?') or claim['expected_kind'] in ('exit', 'output_inline')
                 or re.search(r'(?i)wrong code|miscompil|wrong (result|value|output|answer)|\bat run ?time\b|\bprints?\b|\bexit(s| code| status)\b|\bsegfaults?\b|\bhangs?\b', title + ' ' + claim['expected_text'] + ' ' + claim['got_text']))
    if about_run and claim['got_kind'] not in ('compile_error', 'ice', 'accepts'):
        for c in cases:
            ks = [s['kind'] for s in c['steps'] if s['kind'] not in ('skip', 'refline', 'refline-run')]
            if not ks or any(k != 'compile' for k in ks): continue
            a = strip_prefix(list([s for s in c['steps'] if s['kind'] == 'compile'][-1]['argv']))
            if any(x in ('-c', '-S', '-E', '-fsyntax-only', '-shared', '-M', '-MM') for x in a): continue
            if not any(re.search(r'\bmain\s*\(', t) for t in c['files'].values()): continue
            out = a[a.index('-o') + 1] if '-o' in a and a.index('-o') + 1 < len(a) else 'a.out'
            out = out if out.startswith('/') else './' + out
            c['steps'].append({'argv': [out], 'raw': shlex.quote(out), 'join': '&&', 'complex': False, 'kind': 'run'})
            if 'run-step-added' not in r['notes']: r['notes'].append('run-step-added')
    for c in cases:
        place_files(c)
        for n, t in c['files'].items():
            if not safe_name(n): r['fail'] = 'unsafe-file-name'; return r
            for inc in re.findall(r'^\s*#\s*include\s*"([^"]+)"', t, re.M):
                if inc not in c['files'] and inc.rsplit('/', 1)[-1] not in [x.rsplit('/', 1)[-1] for x in c['files']]: miss.add(inc)
        if any(len(re.findall(r'\bint\s+main\s*\(', t)) > 1 for t in c['files'].values()): r['notes'].append('several-programs-in-one-block')
        if any(s['kind'] == 'script' for s in c['steps']): r['notes'].append('command-is-a-shell-script')
    if miss: r['notes'].append('local-include-not-given:' + ','.join(sorted(miss)))
    r['notes'] = sorted(set(r['notes']))
    r['cases'] = cases
    kinds = [s['kind'] for c in cases[:1] for s in c['steps']]
    if sum(1 for k in kinds if k in ('compile', 'compile-run', 'compile-sh')) > 1 or any(k.startswith('aux') or k == 'script' for k in kinds): r['kinds'].append('multi-step')
    r['ok'] = True
    return r


# ---------- what the repository may hold of a command and of the files: the shape, not the reporter's text

def arg_shape(a, after_o=False):
    if after_o: return '<out>'
    if re.fullmatch(r'-[\w+=.,:/@%-]*', a) and len(a) <= 60: return a
    if a.startswith('-'): return re.match(r'-+[A-Za-z]*', a)[0] + '<…>'
    m = re.search(r'\.([A-Za-z+]{1,4})$', a)
    return '<' + (m[1] if m else 'arg') + '>'


def step_shape(s):
    """`ftlc -std=c++20 -O2 <cpp> -o <out>`: options as written, every other word by its kind"""
    k = s['kind']
    if s['complex'] or k in ('cd', 'export'): return {'kind': k, 'join': s['join'], 'shape': 'sh' if s['complex'] else k}
    a = strip_prefix(list(s['argv']))
    if not a: return {'kind': k, 'join': s['join'], 'shape': ''}
    if k in ('compile', 'compile-run', 'refline'):
        out = [a[0].rsplit('/', 1)[-1]]; prev = ''
        for x in a[1:]:
            out.append('run' if (x == 'run' and len(out) == 1) else arg_shape(x, prev == '-o')); prev = x
        shape = ' '.join(out)
    elif k in ('run', 'refline-run'): shape = '<program>' + (' <args>' if len(a) > 1 else '')
    else: shape = a[0].rsplit('/', 1)[-1] if re.fullmatch(r'[\w.+/-]+', a[0]) else '<command>'
    return {'kind': k, 'join': s['join'], 'shape': shape}


def file_shape(files):
    out = []
    for n, t in files.items():
        m = re.search(r'\.([A-Za-z+]{1,5})$', n)
        out.append({'ext': m[1] if m else '', 'bytes': len(t.encode()), 'sha256': hashlib.sha256(t.encode()).hexdigest()[:16]})
    return out


if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    I = load_issues(sys.argv[1])
    for a in sys.argv[2:]:
        r = extract(I[int(a)])
        cs = r.pop('cases', [])
        print(json.dumps(r, indent=1, ensure_ascii=False))
        for i, c in enumerate(cs):
            print(f'--- case {i} command: {c["command_text"]!r}\n    steps: {[step_shape(s)["shape"] + " [" + s["kind"] + "]" for s in c["steps"]]}')
            for n, t in c['files'].items(): print(f'--- case {i} file {n} ({len(t)} bytes)\n{t[:300]}')
