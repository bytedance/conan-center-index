#include <xsimd/xsimd.hpp>

#if XSIMD_WITH_SVE && XSIMD_VERSION_MAJOR == 9
// Instantiate overloaded intrinsics without requiring SVE execution on the host.
template <class T>
void check_sve_overloads(xsimd::batch<T, xsimd::sve> a,
                         xsimd::batch<T, xsimd::sve> b) {
  using A = xsimd::sve;
  (void)xsimd::bitwise_cast<xsimd::batch<int8_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<uint8_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<int16_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<uint16_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<int32_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<uint32_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<int64_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<uint64_t, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<float, A>>(a);
  (void)xsimd::bitwise_cast<xsimd::batch<double, A>>(a);
  (void)-a;
  (void)(a & b);
  (void)(a | b);
  (void)(a ^ b);
  (void)~a;
  (void)xsimd::bitwise_andnot(a, b);
  (void)xsimd::select(a == b, a, b);
  (void)xsimd::insert(a, T(1), xsimd::index<0>());
}

#define CHECK_SVE(T) \
  template void check_sve_overloads<T>(xsimd::batch<T, xsimd::sve>, \
                                       xsimd::batch<T, xsimd::sve>);
CHECK_SVE(int8_t)
CHECK_SVE(uint8_t)
CHECK_SVE(int16_t)
CHECK_SVE(uint16_t)
CHECK_SVE(int32_t)
CHECK_SVE(uint32_t)
CHECK_SVE(int64_t)
CHECK_SVE(uint64_t)
CHECK_SVE(float)
CHECK_SVE(double)
#undef CHECK_SVE

template <class T>
void check_sve_shifts(xsimd::batch<T, xsimd::sve> a,
                      xsimd::batch<T, xsimd::sve> b) {
  (void)(a << b);
  (void)(a >> b);
}

#define CHECK_SVE_SHIFT(T) \
  template void check_sve_shifts<T>(xsimd::batch<T, xsimd::sve>, \
                                    xsimd::batch<T, xsimd::sve>);
CHECK_SVE_SHIFT(int8_t)
CHECK_SVE_SHIFT(int16_t)
CHECK_SVE_SHIFT(int32_t)
CHECK_SVE_SHIFT(int64_t)
#undef CHECK_SVE_SHIFT
#endif
