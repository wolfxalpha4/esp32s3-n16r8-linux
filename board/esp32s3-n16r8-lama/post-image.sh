#!/bin/sh
set -e

if [ -f "$1/rootfs.jffs2" ]; then
    mv "$1/rootfs.jffs2" "$1/etc.jffs2"
fi
