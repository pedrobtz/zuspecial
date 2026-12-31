// Include first in every C++ unit that evaluates a function.
//
// Keeps GCC on x86_64 from fusing a * b + c into one instruction. With
// Ubuntu 26.04's GCC 15 the fused code rounds differently from SciPy's in
// 39 functions, and complex gamma near 3e154 * (1 + i) overflows to Inf
// where the real part is -Inf (#68). -ffp-contract=off does the same, but
// R CMD check rejects -f flags in src/Makevars. Before any other include, so
// that every template and inline function gets the same setting.
//
// Not on arm64, where SciPy's own build fuses too and the two agree, and not
// for clang, which does not know this pragma.
#ifndef ZSP_FP_H
#define ZSP_FP_H

#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__)
#pragma GCC optimize("fp-contract=off")
#endif

#endif
