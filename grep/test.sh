#!/bin/bash

SUCCESS_COUNT=0
FAIL_COUNT=0
DIFF_RES=""
TEST_FILE="text.txt"
MY_GREP_FILE="res.txt"
GREP_FILE="ex.txt"

for parametrs1 in -v -c -l -n -h -o -i
do
  for parametrs2 in -v -c -l -n -h -o -i
  do
      for parametrs3 in -v -c -l -n -h -o -i
      do
        for parametrs4 in -v -c -l -n -h -o -i
        do
          if [ $parametrs1 != $parametrs2 ] && [ $parametrs2 != $parametrs3 ] && [ $parametrs1 != $parametrs3 ] && [ $parametrs1 != $parametrs4 ] && [ $parametrs2 != $parametrs4 ] && [ $parametrs3 != $parametrs4 ] 
          then
            test="-f pattern.txt $parametrs1 $parametrs2 $parametrs3 $parametrs4 $TEST_FILE"
            echo "$test"
            ./s21_grep $test > $MY_GREP_FILE
            grep $test > $GREP_FILE
            DIFF_RES="$(diff -s $MY_GREP_FILE $GREP_FILE)"
            if [ "$DIFF_RES" == "Files $MY_GREP_FILE and $GREP_FILE are identical" ]
              then
               (( SUCCESS_COUNT++ ))
             else
               echo "FAIL - $test"
               (( FAIL_COUNT++ ))
            fi
            rm $MY_GREP_FILE $GREP_FILE
          fi
        done
      done
  done
done

echo "SUCCESS: $SUCCESS_COUNT"
echo "FAIL: $FAIL_COUNT"