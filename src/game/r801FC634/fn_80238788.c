#include "m2c_prelude.h"

M2C_UNK fn_80235B4C();

double fn_80238788(double x) {
    double fn_80235B4C(double);
    return fn_80235B4C(x);
}

double __ieee754_fmod(double, double);

double fn_802387A8(double x, double y) {
    return __ieee754_fmod(x, y);
}

double __ieee754_pow(double, double);

double pow(double x, double y) {
    return __ieee754_pow(x, y);
}
