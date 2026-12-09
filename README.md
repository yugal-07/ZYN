# ZYN

A tiny Unix shell written in C. It prints a `ZYN >` prompt, reads a line, and runs the command in a child process — enough to feel like a shell, small enough to read in one sitting.

## Build

```sh
gcc shell.c -o zyn
```

## Run

```sh
./zyn
```

Typing `zyn` from anywhere works after installing the binary on your `PATH`:

```sh
cp zyn ~/.local/bin/zyn
chmod +x ~/.local/bin/zyn
```

