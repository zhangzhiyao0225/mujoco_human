#ifndef BIT_OP_HPP
#define BIT_OP_HPP

#define OP_SET_BIT(x, n) (x |= (1 << n))
#define OP_CLEAR_BIT(x, n) (x &= ~(1 << n))
#define OP_GET_BIT(x, n) (x & (1 << n))
#define OP_TOGGLE_BIT(x, n) (x ^= (1 << n))

#endif