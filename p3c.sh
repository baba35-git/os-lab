#!/bin/sh

echo "Enter a number:"
read n

i=1

while [ $i -le 10 ]
do
    result=`expr $n \* $i`

    echo "$n x $i = $result"

    i=`expr $i + 1`
done
