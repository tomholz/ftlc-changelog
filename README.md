# ftlc-changelog

An unofficial, evidence-based record of what changes between releases of the
[FTLC](https://github.com/rysana-os/ftlc) C and C++ compiler.

**Status: in preparation.** Nothing here is ready to be relied on yet.

This project is not affiliated with Rysana, Inc. FTLC is their work and their trademark; upstream's own notes
are in [`docs/changes.md`](https://github.com/rysana-os/ftlc/blob/master/docs/changes.md) of the FTLC source.
The aim here is to add to those notes, for users and for the maintainers: which reported examples behave
differently from one release to the next, measured on the released binaries, and what the source differences
between releases show.

## What it will contain

- One page per release, and a `CHANGELOG.md` over all of them. Every entry says how it is known: **tested** on
  the released binaries, **stated upstream**, or **read from the source difference**.
- A table of public issue examples against releases: in which release an example starts to behave as expected,
  and in which it stops.
- The data behind the pages as JSON, the scripts that produce it, and a description of the method with its
  measured error rate and its limits.

## Licence

MIT, see [LICENSE](LICENSE).
