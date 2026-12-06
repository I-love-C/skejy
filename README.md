# Skejy

A simple, lightweight desktop application for keeping track of things, writing notes, and organizing your thoughts. 

This is a personal hobby project built with C++17 and FLTK 1.4.5 The goal is to keep the project small and simple.

## Building the Project
- On linux for linux    : ``make linux``
- On linux for windows  : ``make windows``
- With docker for linux : ``make docker``

# Downloading - First release
```bash
curl -L https://github.com/I-love-C/skejy/releases/download/v0.1.0/skejy-v0.1.0-linux-x86_64.tar.gz | tar -xz
```

## Running the Application

Skejy requires a Whisper model to do transcription

Set the environment variabe **SKEJY_MODEL_PATH** or download this model since it is the hardcoded default.

Default model:
```bash
wget https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-tiny.en-q5_1.bin
```

You can download other models by following the instructions in /third_party/whisper.cpp/models/README.md
or the tiny model with the following command.
```bash
cd third_party/whisper.cpp/models
./download-ggml-model.sh tiny
```
