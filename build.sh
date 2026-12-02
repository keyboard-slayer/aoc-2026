#!/bin/sh

if [ ! -d ./.venv ]; then
    python -m venv .venv
    ./.venv/bin/pip install git+https://git.cute.engineering/keyb/buildkit
fi

./.venv/bin/buildkit run day-$1 -- ./src/day$1/input.txt
