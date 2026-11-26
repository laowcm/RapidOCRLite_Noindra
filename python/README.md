# RapidOCRLite (Noindra fork)

This repository is a modified fork of
[RapidAI/RapidOCRLite](https://github.com/RapidAI/RapidOCRLite) and remains
licensed under the Apache License 2.0.

The Indra OCR models and everything that belonged to them have been removed:
their weights (OpenRAIL-M, not Apache-2.0), the native pipeline, the Python
bindings and wrappers, the generated comparison outputs, and the
research-only OmniDocBench benchmark data. `model_type="lite"` is therefore
reserved: every lite request fails with an unsupported-model error.

Use the native PP-OCRv6 engine (C ABI, C++, Python, Java) with PP-OCRv6 ONNX
models. Upstream documentation describes features that this fork no longer
contains; refer to the code and `docs/API.md` instead.

This is not an official RapidOCRLite release.
