struct Big { int n; char room[4000]; Big() : n(1) {} };
Big* one() { return new Big; }
