#include "register.hh"
#include <cstring>

Register::Register()
{
    I = 0;
    memset(V, 0, sizeof(V));
}
