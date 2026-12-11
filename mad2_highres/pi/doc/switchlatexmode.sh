#!/usr/bin/env bash

usage() {
  echo "Usage: $0 <file> <mode>"
  echo "  mode: handout or slides"
  exit 1
}

# check number of args
if [ $# -ne 2 ]; then
  usage
fi
file=$1
mode=$2

if [ "$mode" != "handout" ] && [ "$mode" != "slides" ]; then
  usage
fi

if [ "$mode" == "handout" ]; then
  font="12pt"
else
  font="14pt"
fi

sed -i -e "s/^[\\]documentclass.*}/\\\\documentclass[a4paper,$font]{extarticle}/g" -e "s/^[\\]include{..\/lib\/.*}/\\\\include{..\/lib\/lib$mode.tex}/g" "$file"

exit 0