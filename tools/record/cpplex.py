"""A small C and C++ tokenizer: enough to tell code from comments and to read string literals.

It does not preprocess: every line of a file is read, whichever target it is for.
"""
import re

_TOKEN = re.compile(
    r"""
    (?P<ws>\s+)
  | (?P<lcom>//[^\n]*)
  | (?P<bcom>/\*.*?\*/)
  | (?P<raw>(?:u8|u|U|L)?R"(?P<delim>[^()\\\s]{0,16})\((?P<rawbody>.*?)\)(?P=delim)")
  | (?P<str>(?:u8|u|U|L)?"(?:[^"\\\n]|\\.|\\\n)*")
  | (?P<chr>(?:u8|u|U|L)?'(?:[^'\\\n]|\\.)+')
  | (?P<num>\.?\d(?:[eEpP][+-]|[\w.]|'(?=\w))*)
  | (?P<id>[A-Za-z_$][\w$]*)
  | (?P<punct>::|->|.)
    """,
    re.S | re.X,
)

_SIMPLE = {"n": "\n", "t": "\t", "r": "\r", "0": "\0", "a": "\a", "b": "\b", "f": "\f", "v": "\v", "e": "\x1b",
           "\\": "\\", '"': '"', "'": "'", "?": "?", "\n": ""}
_ESC = re.compile(r"\\(x[0-9A-Fa-f]+|[0-7]{1,3}|u[0-9A-Fa-f]{4}|U[0-9A-Fa-f]{8}|.)", re.S)


def _unescape(m):
    e = m.group(1)
    if e[0] == "x":
        return chr(int(e[1:], 16) & 0x10FFFF)
    if e[0] in "01234567":
        return chr(int(e, 8))
    if e[0] in "uU" and len(e) > 1:
        return chr(int(e[1:], 16))
    return _SIMPLE.get(e, e)


def string_value(text):
    """The characters a string-literal token stands for (prefixes dropped, escapes decoded)."""
    q = text.index('"')
    if q and text[q - 1] == "R":
        open_paren = text.index("(", q)
        delim = text[q + 1:open_paren]
        return text[open_paren + 1:len(text) - len(delim) - 2]
    return _ESC.sub(_unescape, text[q + 1:-1])


class Tok:
    __slots__ = ("kind", "text", "line")

    def __init__(self, kind, text, line):
        self.kind, self.text, self.line = kind, text, line

    def __repr__(self):
        return "%s:%r@%d" % (self.kind, self.text, self.line)


def tokens(src):
    """Tokens of a source text without white space and comments.

    kind is one of: id, num, str (value decoded, adjacent literals joined), chr, punct.
    """
    out = []
    line = 1
    for m in _TOKEN.finditer(src):
        kind = m.lastgroup
        text = m.group()
        if kind in ("ws", "lcom", "bcom"):
            line += text.count("\n")
            continue
        if kind in ("delim", "rawbody"):
            kind = "raw"
        if kind in ("raw", "str"):
            value = string_value(text)
            if out and out[-1].kind == "str":
                out[-1].text += value
            else:
                out.append(Tok("str", value, line))
        else:
            out.append(Tok(kind, text, line))
        line += text.count("\n")
    return out


def comment_free(src):
    """The text with comments replaced by a space (string literals kept as written)."""
    parts = []
    last = 0
    for m in _TOKEN.finditer(src):
        if m.lastgroup in ("lcom", "bcom"):
            parts.append(src[last:m.start()])
            parts.append(" " + "\n" * m.group().count("\n"))
            last = m.end()
    parts.append(src[last:])
    return "".join(parts)


def matching(toks, i):
    """Index of the token that closes the bracket opened at toks[i], or -1."""
    pairs = {"(": ")", "{": "}", "[": "]"}
    open_, close = toks[i].text, pairs[toks[i].text]
    depth = 0
    for j in range(i, len(toks)):
        t = toks[j]
        if t.kind != "punct":
            continue
        if t.text == open_:
            depth += 1
        elif t.text == close:
            depth -= 1
            if depth == 0:
                return j
    return -1
