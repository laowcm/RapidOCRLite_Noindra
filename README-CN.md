# RapidOCRLite（Noindra fork）

本仓库是 [RapidAI/RapidOCRLite](https://github.com/RapidAI/RapidOCRLite) 的修改版
fork，仍按 Apache License 2.0 发布。

已移除 Indra OCR 及其全部相关产物：模型权重（OpenRAIL-M，非 Apache-2.0）、原生流水线、
Python 绑定与包装、生成的对比输出，以及仅限研究用途的 OmniDocBench 基准数据。
因此 `model_type="lite"` 成为保留值：任何 lite 请求都会以“不支持该模型”的错误失败。

请使用原生 PP-OCRv6 引擎（C ABI、C++、Python、Java）配合 PP-OCRv6 ONNX 模型。
上游文档中的相关说明已不适用于本仓库，请以代码和 `docs/API.md` 为准。

本仓库不是 RapidOCRLite 官方发布。
