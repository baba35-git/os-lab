#!/bin/sh

echo "Enter filename:"
read filename

lines=`wc -l < $filename`
words=`wc -w < $filename`

echo "Number of lines: $lines"
echo "Number of words: $words"
