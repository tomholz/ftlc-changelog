#pragma once
namespace { struct Tag {}; }
static int counter = 0;
static int bump() { return ++counter; }
