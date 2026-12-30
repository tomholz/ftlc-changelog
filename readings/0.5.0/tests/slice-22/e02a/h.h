#pragma once
#define LOCAL static
LOCAL int counter = 0;
LOCAL int bump() { return ++counter; }
