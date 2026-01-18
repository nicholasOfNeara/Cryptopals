#! /bin/bash

SET=$1
Q=$2

QPATH="Set$SET/Q$Q.cpp"

touch $QPATH

cat boilerplate.txt > $QPATH