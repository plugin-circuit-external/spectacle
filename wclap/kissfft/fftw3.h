// Not FFTW, but its few functions that Spectacle calls, made of KISS FFT: FFTW is under the GPL.
// It computes the same sums, only the forward transform of real floats exists.
#pragma once
#include "kiss_fftr.h"
#include <stdlib.h>

#define FFTW_MANGLE_DOUBLE(name) fftw_##name
#define FFTW_MANGLE_FLOAT(name) fftwf_##name
#define FFTW_MANGLE_LONG_DOUBLE(name) fftwl_##name
#define FFTW_MEASURE 0
#define FFTW_ESTIMATE 64

typedef kiss_fft_cpx fftwf_complex;
typedef struct kiss_fftr_state fftwf_plan_s, *fftwf_plan;

inline void *fftwf_malloc(size_t size) { return malloc(size); }
inline void fftwf_free(void *memory) { free(memory); }
inline fftwf_plan fftwf_plan_dft_r2c_1d(int size, float *, fftwf_complex *, unsigned) { return kiss_fftr_alloc(size, 0, nullptr, nullptr); }
inline void fftwf_execute_dft_r2c(fftwf_plan plan, float *in, fftwf_complex *out) { kiss_fftr(plan, in, out); }
inline void fftwf_destroy_plan(fftwf_plan plan) { kiss_fftr_free(plan); }

// Named in FFT_util.h, never used
typedef double fftw_complex[2];
typedef long double fftwl_complex[2];
typedef struct fftw_plan_s *fftw_plan;
typedef struct fftwl_plan_s *fftwl_plan;
void *fftw_malloc(size_t);
void *fftwl_malloc(size_t);
void fftw_free(void *);
void fftwl_free(void *);
void fftw_destroy_plan(fftw_plan);
void fftwl_destroy_plan(fftwl_plan);
