#include "../color/ziran_color.h"
#include "../python/py_common.h"
#include <zx.h>

static Value convert(Value operation, Value args) {
  Value kw;
  size_t count = py_split_args(args, &kw);
  if (count > 3) {
    py_throw("TypeError", "color conversion requires three coordinates");
  }
  int mode = (int)zx_number(operation);
  const char *rgb[] = {"r", "g", "b"}, *yiq[] = {"y", "i", "q"};
  const char *hls[] = {"h", "l", "s"}, *hsv[] = {"h", "s", "v"};
  const char **names = mode == 1 ? yiq : mode == 3 ? hls : mode == 5 ? hsv : rgb;
  py_validate_keywords(kw, count, names, 3);
  double c[3];
  for (int n = 0; n < 3; n++) {
    Value value = py_require_arg(args, count, n, kw, names[n]);
    if (!zxv_is_number(value) && !zx_equal(zxv_typeof(value), zx("boolean"))) {
      py_throw("TypeError", "color coordinates must be real numbers");
    }
    c[n] = zx_number(value);
  }
  double result[3];
  if (!zx_color_convert(mode, c, result)) {
    py_throw(isnan(c[0]) ? "ValueError" : "OverflowError", "invalid hue");
  }
  return py_tuple_from_array(zx_list(result[0], result[1], result[2]));
}

static void zx_module_init(void) {
  zxv_export("rgb_to_yiq", zxv_bind(convert, zx(ZX_RGB_TO_YIQ)),
             "(r: number, g: number, b: number) => [number, number, number]");
  zxv_export("yiq_to_rgb", zxv_bind(convert, zx(ZX_YIQ_TO_RGB)),
             "(y: number, i: number, q: number) => [number, number, number]");
  zxv_export("rgb_to_hls", zxv_bind(convert, zx(ZX_RGB_TO_HLS)),
             "(r: number, g: number, b: number) => [number, number, number]");
  zxv_export("hls_to_rgb", zxv_bind(convert, zx(ZX_HLS_TO_RGB)),
             "(h: number, l: number, s: number) => [number, number, number]");
  zxv_export("rgb_to_hsv", zxv_bind(convert, zx(ZX_RGB_TO_HSV)),
             "(r: number, g: number, b: number) => [number, number, number]");
  zxv_export("hsv_to_rgb", zxv_bind(convert, zx(ZX_HSV_TO_RGB)),
             "(h: number, s: number, v: number) => [number, number, number]");
}
