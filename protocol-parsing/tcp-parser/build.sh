#!/bin/bash
set -x


off_by_one_write() {
	gcc -Wall -Wextra   -fsanitize=address   -fno-omit-frame-pointer  off_by_one_write.c
}

case $1 in
	off*)
		off_by_one_write
		;;
	*)
		echo "specify arg"
		;;
esac
set +x
