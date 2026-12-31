<p align="center"><img src="screenshots/logo.png" alt="VoxCPM 2026 logo" width="96"></p>
<h1 align="center">VoxCPM 2026</h1>
<p align="center">Tokenizer-free multilingual text-to-speech from OpenBMB: a 2B model speaking 30 languages at 48 kHz, with voice design from a text description and cloning from a short audio clip, running locally on CUDA or CPU</p>
<p align="center"><b>VoxCPM 2026 2.0.3 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-2.0.3-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_voxcpm-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

VoxCPM is an open-source text-to-speech system from OpenBMB, released under Apache-2.0. The repository at github.com/OpenBMB/VoxCPM was created on 16 September 2025 and on 31 December 2026 it showed 47,053 stars, 5,309 forks, was last pushed on 9 November 2026 and is not archived. The latest tagged release is 2.0.3, published on 11 May 2026, after the big VoxCPM2 release 2.0.0 on 6 April 2026 and patches 2.0.1 and 2.0.2 the same week. The package is on PyPI as voxcpm, installs with pip, and requires Python 3.10 to 3.12, PyTorch 2.5.0 or newer and CUDA 12.0 or newer for GPU work.

VoxCPM2 is a 2B parameter model built on the MiniCPM-4 backbone and trained on over two million hours of multilingual speech. It skips discrete audio tokens entirely and generates continuous speech latents through a diffusion autoregressive pipeline of LocEnc, TSLM, RALM and LocDiT inside the AudioVAE V2 latent space, which is what lets it produce 48 kHz audio directly. Thirty languages are supported with no language tag, plus Sichuan, Cantonese, Wu, Dongbei, Henan, Shaanxi, Shandong, Tianjin and Minnan dialects of Chinese.

Three modes cover most real work. Voice Design builds a voice from a plain description such as a young woman with a gentle, sweet voice, with no reference audio at all. Controllable Cloning takes a short reference clip and lets a control instruction steer emotion, pace and style while keeping the timbre. Ultimate Cloning uses the reference clip and its transcript so the model continues from the clip and keeps every nuance. Older VoxCPM1.5 at 0.6B and VoxCPM-0.5B at 0.5B stay available for lighter machines. This page is an independent reference for the Windows install; the button above leads to our own download page.

## Screenshots

![VoxCPM 2.0.3 web demo landing view with the VoxCPM logo, the three speech generation modes, the Reference Audio drop zone, the Ultimate Cloning toggle, Control Instruction and Target Text fields and the Generate Speech button](screenshots/voxcpm-2026-1.jpg)

![VoxCPM 2.0.3 web demo with an example control instruction and target text filled in and Advanced Settings open, showing reference audio enhancement, text normalization, CFG Scale, LocDiT steps and the seed field](screenshots/voxcpm-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_voxcpm-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Thirty languages from one model:** Detects nothing and asks for no language tag: feed Arabic, Burmese, Chinese, Danish, Dutch, English, Finnish, French, German, Greek, Hebrew, Hindi, Indonesian, Italian, Japanese, Khmer, Korean, Lao, Malay, Norwegian, Polish, Portuguese, Russian, Spanish, Swahili, Swedish, Tagalog, Thai, Turkish or Vietnamese and the model synthesizes it. Nine Chinese dialects are also listed. In the project's internal 30-language ASR test over 500 samples per language, average error was 1.68 percent.
- **Voice Design without a reference clip:** Put a description in parentheses at the start of the text, for example a young woman with a gentle and sweet voice, and the model invents a matching voice. Gender, age, tone, emotion and pace all respond to the wording. On InstructTTSEval-EN the published scores are 84.2 APS, 83.2 DSD and 71.4 RP.
- **Controllable cloning and Ultimate Cloning:** Clone from a short reference wav and still steer emotion and speed with control instructions. Ultimate Cloning additionally takes the reference transcript and treats the clip as a spoken prefix, continuing the speech while keeping timbre, rhythm and expression. The web demo exposes all three as separate modes with the reference clip, a toggle for Ultimate Cloning and fields for control instruction and target text.
- **48 kHz output with no upsampler:** AudioVAE V2 encodes 16 kHz reference audio and decodes directly to studio-quality 48 kHz, with built-in super-resolution, so no separate enhancement pass is required. The older VoxCPM1.5 stays at 44.1 kHz and VoxCPM-0.5B at 16 kHz if you need a smaller model.
- **Streaming and faster inference:** generate_streaming yields chunks as they are produced, and 2.0.3 replaced the streaming VAE decode with a stateful StreamingVAEDecoder that only processes the newest latent patch. Real-time factor is about 0.30 on an RTX 4090 in plain PyTorch and about 0.13 through Nano-vLLM.
- **Gradio web demo you can run locally:** python app.py --port 8808 starts the browser interface shown in the screenshots: logo header, the three usage modes, a reference audio drop zone, a transcript-guided cloning toggle, control instruction and target text boxes, an Advanced Settings panel and the generated audio player. --device accepts auto, cpu, mps, cuda or an indexed device such as cuda:0.
- **Command line for batch jobs:** The voxcpm console script covers design, clone, batch and validate. voxcpm design needs only text and an output path, voxcpm clone takes reference audio or prompt audio plus transcript, voxcpm batch walks an input list into an output directory, and each command accepts --device. The timestamps extra adds --timestamps, --timestamp-level word or char and --timestamp-language for subtitle timing.
- **Fine-tuning with SFT and LoRA:** Five to ten minutes of audio is enough to adapt a speaker, language or domain. LoRA is the recommended route and runs through scripts/train_voxcpm_finetune.py with conf/voxcpm_v2/voxcpm_finetune_lora.yaml, while full fine-tuning uses conf/voxcpm_v2/voxcpm_finetune_all.yaml. lora_ft_webui.py opens a training and inference interface on port 7860, and voxcpm validate checks a JSONL manifest before a run starts.
- **Serving options for production:** Nano-vLLM-VoxCPM is a dedicated engine with concurrent requests and an async API, installable with pip install nano-vllm-voxcpm. vLLM-Omni is the official omni-modal serving route and exposes an OpenAI-compatible /v1/audio/speech endpoint. For machines without Python, llama.cpp-omni runs VoxCPM2 GGUF weights on CPU, Metal, CUDA or Vulkan, and audio.cpp, VoxCPM.cpp, VoxCPM-ONNX, VoxCPMANE and several ComfyUI nodes round out the community ports.
- **Published benchmark numbers:** On Seed-TTS-eval, VoxCPM2 scores 1.84 WER and 75.3 SIM on the English set, 0.97 CER and 79.5 SIM on the Chinese set and 8.13 CER and 75.3 SIM on the hard set. On CV3-eval multilingual data the reported numbers are 3.65 for Chinese, 5.00 English, 8.55 hard Chinese, 8.48 hard English, 5.96 Japanese, 5.69 Korean, 4.77 German, 3.80 Spanish, 9.85 French, 4.25 Italian and 5.21 Russian.
- **Apache-2.0, commercial use allowed:** Code and weights are both released under Apache-2.0 by OpenBMB, the license file ships in the repository and in this page's download folder, and the project states the model is free for commercial use. The authors still ask that synthetic audio is clearly marked and forbid using the voice cloning for impersonation, fraud or disinformation.
- **What changed in 2.0.3:** The May 2026 patch adds voxcpm validate for JSONL training manifests, optional ref_audio entries in fine-tuning data, an explicit --device flag for inference commands, a stateful streaming VAE decoder, weights_only loading for legacy LoRA checkpoints, a LoRA rank mismatch reload fix in the training web UI, an MPS float32 default on Apple Silicon, and fixes for CUDA Graph dynamic shapes and CPU attention masks.

## What's new in 2.0.3

- **Thirty languages from one model**
- **Voice Design without a reference clip**
- **Controllable cloning and Ultimate Cloning**
- **48 kHz output with no upsampler**

## How to install

1. Open PowerShell and create an environment with Python 3.12, for example py -3.12 -m venv voxcpm-env followed by voxcpm-env\Scripts\Activate.ps1. Python 3.13 is not supported yet.
2. Install the package: pip install voxcpm. On a machine with an NVIDIA card make sure the torch wheel matches your CUDA version; CUDA 12.0 or newer is required for GPU inference.
3. Optionally pre-download the weights to a local folder with pip install modelscope and snapshot_download("OpenBMB/VoxCPM2", local_dir="./pretrained_models/VoxCPM2"). Otherwise the first run pulls openbmb/VoxCPM2 from Hugging Face automatically.
4. Start the browser demo with python app.py --port 8808 and open http://localhost:8808. Pick the device with --device auto, cpu, mps, cuda or cuda:0; auto prefers CUDA when a GPU is present.
5. In the demo choose a mode. For Voice Design leave the reference audio empty and write the voice description in the Control Instruction box. For Controllable Cloning upload a short clip and add style text. For Ultimate Cloning upload the clip, switch the Ultimate Cloning toggle on and let the ASR model fill the transcript, or type it yourself.
6. Fill the Target Text box, open Advanced Settings if you want to change CFG Scale, the LocDiT steps or the seed, then press Generate Speech. Defaults are CFG 2.0, 10 steps and a random seed; the successful seed is written back to the field for reproducibility.
7. For scripted work use the CLI instead: voxcpm design --text "..." --output out.wav, add --control for a style prompt and --seed for a fixed result, or voxcpm clone --reference-audio voice.wav for cloning. voxcpm batch --input list.txt --output-dir outs runs a whole list.
8. In Python, load the model with VoxCPM.from_pretrained("openbmb/VoxCPM2", load_denoiser=False) and call model.generate(text=..., cfg_value=2.0, inference_timesteps=10, seed=42). Voice design descriptions go in parentheses at the front of the text, cloning passes reference_wav_path, and ultimate cloning passes prompt_wav_path plus prompt_text.
9. For fine-tuning, prepare a JSONL manifest with text and audio fields, check it with voxcpm validate --manifest train.jsonl, then run scripts/train_voxcpm_finetune.py with the LoRA config for the light route. lora_ft_webui.py gives the same workflow a browser front end on port 7860.
10. When throughput matters, move serving to Nano-vLLM-VoxCPM or vLLM-Omni, or compile llama.cpp-omni and run voxcpm2-cli against VoxCPM2 GGUF weights if the deployment target is a CPU-only machine.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. There is no MSI or EXE installer: the package runs from Python in PowerShell. Linux and macOS use the same pip command, and macOS can run on MPS through --device mps | Windows 11 x64 with an NVIDIA GPU |
| Python | Python 3.10 or newer, strictly below 3.13. Release 2.0.3 clarified the constraint as >=3.10,<3.13 in the docs | Python 3.12 |
| PyTorch and CUDA | PyTorch 2.5.0 or newer and CUDA 12.0 or newer for the GPU path. The CPU path works with the same package and just runs slower | Latest stable PyTorch wheel built for your CUDA version |
| GPU and VRAM | VoxCPM2 uses about 8 GB of VRAM, VoxCPM1.5 about 6 GB and VoxCPM-0.5B about 5 GB. Real-time factor is roughly 0.30 on an RTX 4090 and about 0.13 through Nano-vLLM | NVIDIA RTX 4090 class card with 8 GB free |
| Disk Space | The 2B weights are the bulk of the download from Hugging Face or ModelScope, and the first run caches them in the local model directory. The Python environment with torch is a few gigabytes on its own | 15 GB free plus room for reference audio and outputs |
| Internet | Needed on first run to pull the weights, or pre-download them with modelscope snapshot_download into a local folder and pass that path to from_pretrained. After that, synthesis is offline | A fast link or a ModelScope mirror for the initial weight download |
| Audio tools | soundfile writes the wav files in the examples. Word and character timestamps need the extra voxcpm[timestamps], which installs stable-ts. The Gradio demo needs gradio 6, which comes as a dependency of the package | The default extras, add timestamps only if you need subtitle timing |

## Compatibility

- Windows 10 and Windows 11 x64 through Python and pip in PowerShell, no native installer exists
- Linux and macOS use the same package; Apple Silicon runs on MPS and defaults low-precision tensors to float32
- Python >=3.10,<3.13, with 3.12 recommended and 3.13 explicitly excluded
- PyTorch >=2.5.0 and CUDA >=12.0 for the GPU path; CPU inference works without a GPU
- VRAM: about 8 GB for VoxCPM2 2B, about 6 GB for VoxCPM1.5 0.6B, about 5 GB for VoxCPM-0.5B
- Sample rates: 48 kHz for VoxCPM2, 44.1 kHz for VoxCPM1.5, 16 kHz for VoxCPM-0.5B
- Languages: 30, plus nine Chinese dialects; no language tag needed
- Fine-tuning: full SFT and LoRA, training and inference web UI at lora_ft_webui.py
- Serving: Nano-vLLM-VoxCPM, vLLM-Omni with an OpenAI-compatible /v1/audio/speech endpoint, llama.cpp-omni GGUF builds for CPU, Metal, CUDA and Vulkan
- License: Apache-2.0 for code and weights, commercial use allowed
- Source: github.com/OpenBMB/VoxCPM, 47,053 stars, 5,309 forks, created 16 September 2025, last push 9 November 2026, not archived
- Latest release 2.0.3 published 11 May 2026; VoxCPM2 release 2.0.0 published 6 April 2026

## FAQ

<details>
<summary>Is VoxCPM free for commercial use?</summary>

Yes. Code and model weights are released under Apache-2.0, so commercial use, modification and redistribution are allowed under the license terms. The project asks that generated audio is clearly marked as synthetic and forbids using voice cloning for impersonation, fraud or disinformation.

</details>

<details>
<summary>Which Windows file do I download?</summary>

There is no Windows installer. The project ships as a Python package: install Python 3.12, create a virtual environment, run pip install voxcpm, then either start python app.py --port 8808 for the browser demo or use the voxcpm command line. The package pulls gradio, torch and the rest of its dependencies from PyPI.

</details>

<details>
<summary>Which Python version do I need?</summary>

Python 3.10 or newer, but below 3.13. Release 2.0.3 changed the documentation to state the range as >=3.10,<3.13 because 3.13 was failing on some dependencies. Python 3.12 is the recommended choice.

</details>

<details>
<summary>How much VRAM does VoxCPM2 need?</summary>

About 8 GB. VoxCPM1.5 needs about 6 GB and VoxCPM-0.5B about 5 GB. On a machine without a supported GPU the model still runs on CPU through --device cpu, it just becomes a lot slower than real time.

</details>

<details>
<summary>Does it need a GPU at all?</summary>

No. CPU, CUDA, MPS and indexed CUDA devices like cuda:0 are all accepted by --device, and auto picks the best available. For CPU-only or edge machines there are also llama.cpp-omni and audio.cpp builds that run GGUF weights without Python; the project reports a real-time factor of about 1.76 for the Q8_0 build on an Apple M4 Pro.

</details>

<details>
<summary>What is the difference between the three cloning modes?</summary>

Controllable Cloning copies the timbre from a reference clip and lets a control instruction adjust emotion, pace and style. Ultimate Cloning also takes the transcript of the reference clip and treats it as a spoken prefix, continuing from it to preserve fine vocal detail. Voice Design needs no reference audio at all: the voice is created from a written description.

</details>

<details>
<summary>Why do results change between runs?</summary>

The seed is random by default, so each press of Generate Speech produces a new take. Fix the Seed field or pass --seed and the result becomes reproducible. The project also warns that voice design and controllable cloning can need one to three attempts before the voice or style lands where you wanted it.

</details>

<details>
<summary>How do I get faster than real time?</summary>

On an RTX 4090 the standard PyTorch path runs at roughly 0.30 real-time factor and Nano-vLLM-VoxCPM at about 0.13. Install it with pip install nano-vllm-voxcpm for concurrent requests, or use vLLM-Omni and call the OpenAI-compatible /v1/audio/speech endpoint. The streaming API also returns audio chunk by chunk.

</details>

<details>
<summary>Can I fine-tune it on my own voice or language?</summary>

Yes. Both full fine-tuning and LoRA are supported, and the docs say five to ten minutes of audio is enough to adapt a speaker, language or domain. Prepare a JSONL manifest, run voxcpm validate --manifest train.jsonl to catch bad paths, sample rates and durations first, then run scripts/train_voxcpm_finetune.py with the LoRA or full config, or open lora_ft_webui.py.

</details>

<details>
<summary>How do I see the timestamp of each word?</summary>

Install the extra with pip install "voxcpm[timestamps]" and add --timestamps to a CLI command, with --timestamp-level word or char and --timestamp-language for the language. The README notes that character timestamps are best effort and come from word alignment.

</details>

<details>
<summary>Do I have to download weights from Hugging Face?</summary>

No. ModelScope mirrors are published for every version, so pip install modelscope followed by snapshot_download("OpenBMB/VoxCPM2", local_dir="./pretrained_models/VoxCPM2") gives you a local folder that from_pretrained accepts directly. Once weights are cached, synthesis runs offline.

</details>

<details>
<summary>What changed in 2.0.3?</summary>

Added voxcpm validate for training manifests and optional ref_audio entries in fine-tuning data, added a --device flag for inference commands, made streaming VAE decode stateful so it only processes the newest latent patch, hardened legacy LoRA checkpoint loading with weights_only, fixed a LoRA rank mismatch in the training web UI, defaulted MPS tensors to float32 on Apple Silicon, and fixed CUDA Graph dynamic shapes, CPU attention mask broadcasting and file descriptor leaks.

</details>

<details>
<summary>Where do the screenshots come from?</summary>

Both are frames of the official Gradio web demo shipped in the repository, app.py, rendered locally on Windows-style settings with the package's own assets. The first is the landing view: the VoxCPM logo, the three usage modes, the reference audio drop zone, the Ultimate Cloning toggle, the Control Instruction and Target Text boxes and the Generate Speech button. The second is the same window with an example control instruction and target text typed in and Advanced Settings open, showing reference audio enhancement through ZipEnhancer, text normalization through wetext, CFG Scale, LocDiT steps and the seed field.

</details>

<details>
<summary>Where can I download VoxCPM 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the VoxCPM 2026 2.0.3 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: voxcpm 2026 free download, voxcpm 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_voxcpm-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 OpenBMB (ModelBest / THUHCSI).
