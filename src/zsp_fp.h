// Include first in every C++ unit that evaluates a function.
//
// Keeps GCC on x86_64 Linux from fusing a * b + c into one instruction. With
// Ubuntu 26.04's GCC 15 the fused code rounds differently from SciPy's build
// in 39 functions, past the 64 ulps xsref.yaml allows (#68).
// -ffp-contract=off does the same, but R CMD check rejects -f flags in
// src/Makevars. Before any other include, so that every template and inline
// function gets the same setting.
//
// Linux x86_64 only. On arm64 macOS SciPy's own build fuses too and the two
// agree. On Windows nothing was fused, and the pragma leaves xsf's constants
// in writable data, which tools/check-symbols rejects.
#ifndef ZSP_FP_H
#define ZSP_FP_H

#if defined(__linux__) && defined(__x86_64__) && defined(__GNUC__) && \
    !defined(__clang__)
#pragma GCC optimize("fp-contract=off")
#endif

#endif
