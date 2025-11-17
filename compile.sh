#!/bin/bash
if [ "$EUID" -ne 0 ]; then
  echo "Please run this script as root privilege (use sudo)."
  exit 1
fi

if command -v apt &> /dev/null; then
  apt update
  apt install -y gcc
elif command -v yum &> /dev/null; then
  yum install -y gcc
elif command -v pacman &> /dev/null; then
  pacman -Sy --noconfirm gcc
else
  echo "Unsupported package manager. Please install dependencies manually. (gcc) then try manualy."
  exit 1
fi
clear
gcc http_server.c -o http_server

if [ $? -eq 0 ]; then
  echo "Compilation successful. Executable 'http_server' created."
else
  echo "Compilation failed."
  exit 1
fi
gcc http_server-multi-thread.c -o mt_http_server -l pthread

if [ $? -eq 0 ]; then
  echo "Compilation successful. Executable 'mt_http_server' created."
else
  echo "Compilation failed."
  exit 1
fi
echo "Don't forget that to run these two programs 'http_server' and 'mt_http_server' properly, you must run them with root privilege."
echo "good luck"
echo "mehmet lotfi"
echo "github.com/mehmetlotfi"