#!/bin/sh

(
  LD_PRELOAD=/usr/lib/x86_64-linux-gnu/libstdc++.so.6 \
    /opt/matlab/R2026a/bin/matlab
)
