# Writes a BSD-style archive (names stored as "#1/<length>") with one member.
name = b"a_rather_long_member_name.o\0"
name += b"\0" * (-len(name) % 4)
data = open("used.o", "rb").read()
def head(n, size): return b"%-16s%-12d%-6d%-6d%-8s%-10d`\n" % (n, 0, 0, 0, b"100644", size)
body = head(b"#1/%d" % len(name), len(name) + len(data)) + name + data
open("libbsd.a", "wb").write(b"!<arch>\n" + body + (b"\n" if len(body) % 2 else b""))
