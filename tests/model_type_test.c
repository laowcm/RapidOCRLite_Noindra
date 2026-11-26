/* model_type option: old struct_size, AUTO/PPOCR, removed lite rejection, bad value.
   usage: ppocr_model_type_test <det.onnx> <rec.onnx> <dict.txt> <image> <meta_dir> */
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "rapidocrlite/rapidocrlite.h"

static int failures = 0;
#define CHECK(c, msg) do { if (c) printf("ok   %s\n", msg); else { printf("FAIL %s (%s)\n", msg, rpocr_last_error()); failures++; } } while (0)

static rpocr_image_buffer g_img;
static int lines(rpocr_ocr* o) {
  rpocr_image im = {g_img.width, g_img.height, g_img.rgb};
  rpocr_result r; memset(&r, 0, sizeof r);
  if (rpocr_recognize(o, &im, &r) != RPOCR_OK) return -1;
  int n = (int)r.count; rpocr_result_free(&r); return n;
}

int main(int argc, char** argv) {
  if (argc < 6) { fprintf(stderr, "usage: %s det rec dict image meta_dir\n", argv[0]); return 2; }
  const char *det = argv[1], *rec = argv[2], *dict = argv[3], *img = argv[4], *meta = argv[5];
  if (rpocr_load_ppm(img, &g_img) != RPOCR_OK) { fprintf(stderr, "load: %s\n", rpocr_last_error()); return 2; }
  const size_t old_size = offsetof(rpocr_options, model_type);
  rpocr_options o; rpocr_ocr* h; int ref_pp;

  /* legacy symbol (what old binaries call) writes only the old layout */
  unsigned char buf[sizeof(rpocr_options) + 8]; memset(buf, 0xAB, sizeof buf);
#undef rpocr_options_init
  rpocr_options_init((rpocr_options*)buf);
  CHECK(((rpocr_options*)buf)->struct_size == (int)old_size, "legacy init sets old struct_size");
  CHECK(buf[old_size] == 0xAB && buf[sizeof(rpocr_options)] == 0xAB, "legacy init writes nothing past old layout");
  rpocr_options_init_ex(&o, sizeof o);
  CHECK(o.struct_size == (int)sizeof o && o.model_type == RPOCR_MODEL_AUTO, "init_ex: full size, AUTO default");

  /* NULL options / unset (AUTO) */
  h = rpocr_create(det, rec, dict, NULL); ref_pp = h ? lines(h) : -1; rpocr_destroy(h);
  CHECK(ref_pp > 0, "NULL options + onnx files -> PP-OCR");
  rpocr_options_init_ex(&o, sizeof o);
  h = rpocr_create(det, rec, dict, &o);
  CHECK(h && lines(h) == ref_pp, "unset model_type + onnx files -> PP-OCR"); rpocr_destroy(h);

  /* old struct_size, garbage in the model_type slot must be ignored */
  memcpy(buf, &o, old_size); ((rpocr_options*)buf)->struct_size = (int)old_size;
  ((rpocr_options*)buf)->model_type = 12345;
  h = rpocr_create(det, rec, dict, (rpocr_options*)buf);
  CHECK(h && lines(h) == ref_pp, "old struct_size + PP-OCR files: as before"); rpocr_destroy(h);

  /* explicit PP-OCR */
  o.model_type = RPOCR_MODEL_AUTO; h = rpocr_create(det, rec, dict, &o);
  CHECK(h && lines(h) == ref_pp, "AUTO + onnx files"); rpocr_destroy(h);
  o.model_type = RPOCR_MODEL_PPOCR; h = rpocr_create(det, rec, dict, &o);
  CHECK(h && lines(h) == ref_pp, "PPOCR + onnx files"); rpocr_destroy(h);

  /* the Indra lite model was removed: every lite path fails the same way */
  o.model_type = RPOCR_MODEL_LITE; h = rpocr_create(det, rec, dict, &o);
  CHECK(!h && strstr(rpocr_last_error(), "removed"), "LITE -> unsupported error"); rpocr_destroy(h);
  o.model_type = RPOCR_MODEL_LITE; h = rpocr_create(NULL, NULL, NULL, &o);
  CHECK(!h && strstr(rpocr_last_error(), "removed"), "LITE + NULL det_model -> unsupported error"); rpocr_destroy(h);
  o.model_type = RPOCR_MODEL_AUTO; h = rpocr_create(meta, NULL, NULL, &o);
  CHECK(!h && strstr(rpocr_last_error(), "removed"), "AUTO + meta.json folder -> unsupported error"); rpocr_destroy(h);
  o.model_type = RPOCR_MODEL_PPOCR; h = rpocr_create(meta, rec, dict, &o);
  CHECK(!h && strstr(rpocr_last_error(), "removed"), "PPOCR + meta.json folder -> unsupported error"); rpocr_destroy(h);

  /* invalid value */
  o.model_type = 7; h = rpocr_create(det, rec, dict, &o);
  CHECK(!h && strstr(rpocr_last_error(), "model_type"), "invalid model_type -> error"); rpocr_destroy(h);

  printf("%s (%d failures)\n", failures ? "FAILED" : "ALL PASSED", failures);
  return failures ? 1 : 0;
}
