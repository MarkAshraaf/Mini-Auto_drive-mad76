#!/bin/bash

sudo mkdir -p /etc/systemd/system/user-.slice.d
echo '[Slice]' | sudo tee /etc/systemd/system/user-.slice.d/50-memory.conf
echo 'MemoryMax=8G' | sudo tee -a /etc/systemd/system/user-.slice.d/50-memory.conf # Set user limit to 8GB
sudo systemctl daemon-reload
