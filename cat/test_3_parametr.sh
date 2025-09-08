#!/bin/bash
SUCCESS_COUNT=0
FAIL_COUNT=0
DIFF_RES=""
TEST_FILE="test_text.txt"
MY_CAT_FILE="res.txt"
CAT_FILE="ex.txt"
for parametrs1 in -b -e -n -s -t -v -E -T --number-nonblank --number --squeeze-blank
do
  for parametrs2 in -b -e -n -s -t -v -E -T --number-nonblank --number --squeeze-blank
  do
      for parametrs3 in -b -e -n -s -t -v -E -T --number-nonblank --number --squeeze-blank
      do
        if [ $parametrs1 != $parametrs2 ] && [ $parametrs2 != $parametrs3 ] && [ $parametrs1 != $parametrs3 ]
        then
          test="$parametrs1 $parametrs2 $parametrs3 $TEST_FILE $TEST_FILE "
          echo "$test"
          ./s21_cat $test > $MY_CAT_FILE
          cat $test > $CAT_FILE
          DIFF_RES="$(diff -s $MY_CAT_FILE $CAT_FILE)"
          if [ "$DIFF_RES" == "Files $MY_CAT_FILE and $CAT_FILE are identical" ]
            then
              (( SUCCESS_COUNT++ ))
            else
              (( FAIL_COUNT++ ))
          fi
          rm $MY_CAT_FILE $CAT_FILE
        fi
      done
  done
done
echo "УСПЕШНО: $SUCCESS_COUNT"
echo "ОШИБКИ: $FAIL_COUNT"