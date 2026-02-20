#include "stack.hh"
#include <cstdint>

Stack::Stack()
{
    sp = -1;
}

void Stack::Push(uint16_t value)
{
    stack[++sp] = value;
}

uint16_t Stack::Pop()
{
    return stack[sp--];
}
