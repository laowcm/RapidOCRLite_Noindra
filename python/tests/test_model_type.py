"""rpocr_options.model_type through the Python binding: AUTO/PPOCR and removed lite."""
import ctypes
from pathlib import Path

import pytest

from rapidocr import _native

ROOT = Path(__file__).resolve().parents[2]
DET, REC, DICT = (ROOT / "ci-models" / n for n in ("PP-OCRv6_det_tiny.onnx", "PP-OCRv6_rec_tiny.onnx", "ppocrv6_tiny_dict.txt"))


def opts(mt=None):
    o = _native.default_options()
    o.backend = _native.RPOCR_BACKEND_CPU
    if mt is not None:
        o.model_type = mt
    return o


def test_defaults():
    o = _native.default_options()
    assert o.struct_size == ctypes.sizeof(_native.Options) and o.model_type == _native.RPOCR_MODEL_AUTO


@pytest.mark.parametrize("mt", [None, _native.RPOCR_MODEL_AUTO, _native.RPOCR_MODEL_PPOCR])
def test_ppocr_ok(mt):
    _native.NativeOCR(str(DET), str(REC), str(DICT), opts(mt))


def test_old_struct_size_is_auto():
    o = opts(99)  # garbage beyond the old layout must be ignored
    o.struct_size = _native.Options.model_type.offset
    _native.NativeOCR(str(DET), str(REC), str(DICT), o)


def test_lite_removed(tmp_path):
    (tmp_path / "meta.json").write_text("{}", encoding="utf-8")
    meta = str(tmp_path)
    cases = [
        (str(DET), _native.RPOCR_MODEL_LITE),
        (meta, _native.RPOCR_MODEL_AUTO),
        (meta, _native.RPOCR_MODEL_PPOCR),
        ("", _native.RPOCR_MODEL_LITE),
    ]
    for det, mt in cases:
        with pytest.raises(RuntimeError, match="removed"):
            _native.NativeOCR(det, str(REC), str(DICT), opts(mt))


def test_invalid_model_type():
    with pytest.raises(RuntimeError, match="model_type"):
        _native.NativeOCR(str(DET), str(REC), str(DICT), opts(7))
