#pragma once
int never_defined(int);
struct Shape {
    virtual int area() { return never_defined(2); }
    virtual int other() { return 1; }
};
