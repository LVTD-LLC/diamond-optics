#!/usr/bin/env bash
set -eu
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for cut in ref bright; do
  for i in {0..159}; do
    light=s
    if ((i>=80)); then light=d; fi
    x=$(( (i+20)%80 ))
    if ((x>40)); then x=$((80-x)); fi
    ln -s "$PWD/frames/$cut-$light$x.webp" "$tmp/$cut$i.webp"
  done
done
ffmpeg -v error -y -framerate 12 -i "$tmp/ref%d.webp" -framerate 12 -i "$tmp/bright%d.webp" -filter_complex "
color=c=0x0e131a:s=1200x720:r=12:d=13.3334,format=rgba[bg];
[bg][0]overlay=60:125:format=rgb:shortest=1[l];
[l][1]overlay=660:125:format=rgb:shortest=1,
drawbox=600:105:1:570:color=0x303944:t=fill,
drawtext=font='Liberation Serif':text='Diamond cut comparison':fontcolor=0xf2f2ef:fontsize=43:x=(w-text_w)/2:y=24,
drawtext=font='Liberation Sans':text='STUDIO LIGHTS    /    SIMULATED TILT   ±10°':fontcolor=0xedd3a1:fontsize=16:x=(w-text_w)/2:y=82:enable='lt(n,80)',
drawtext=font='Liberation Sans':text='DIFFUSE DOME    /    SIMULATED TILT   ±10°':fontcolor=0xedd3a1:fontsize=16:x=(w-text_w)/2:y=82:enable='gte(n,80)',
drawtext=font='Liberation Sans':text='Reference round brilliant':fontcolor=white:fontsize=25:x=300-text_w/2:y=627,
drawtext=font='Liberation Sans':text='13-sector brilliant':fontcolor=white:fontsize=25:x=900-text_w/2:y=627,
drawtext=font='Liberation Sans':text='57 facets     /     34.5° crown     /     40.75° pavilion':fontcolor=0xa6b0bd:fontsize=18:x=300-text_w/2:y=667,
drawtext=font='Liberation Sans':text='92 facets     /     25° crown     /     43.2° pavilion':fontcolor=0xa6b0bd:fontsize=18:x=900-text_w/2:y=667,
format=yuv420p" -c:v libx264 -crf 15 -threads 6 -movflags +faststart comparison.mp4
ffmpeg -loglevel error -y -i comparison.mp4 -frames:v 1 preview.png
