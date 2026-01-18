#! /bin/bash

SET=$1
Q=$2

QPATH="Set$SET/Q$Q"

g++ "$QPATH.cpp" -o $QPATH -lcrypto

"./$QPATH"