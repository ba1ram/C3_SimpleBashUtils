#!/bin/bash


make rebuild > /dev/null
clear > /dev/null

temp_list=("i" "and" "is" " ")
file_list=("../common/test_1.txt" "../common/test_2.txt" "../common/pattern_1.txt" "../common/pattern_2.txt" "")
opt_list=("-e" "-i" "-v" "-c" "-l" "-n" "-h" "-s" "-f" "-o" " ")
opt2_list=("e" "i" "v" "c" "l" "n" "h" "s" "o")

success_count=0
fail_count=0
total_count=0


for template in "${temp_list[@]}"; do
    for file in "${file_list[@]}"; do
        for opt in "${opt_list[@]}";do
            for opt2 in "${opt2_list[@]}";do
                if [ "$opt" != "$opt2" ] && [ "$opt" != "-f" ]; then
                    ((total_count++))
                    echo "grep '$opt''$opt2' '$template' '$file':"
                    grep "$opt""$opt2" "$template" "$file" > ../common/test_liresult.txt 2> /dev/null
                    echo "./s21_grep '$opt''$opt2' '$template' '$file':"
                    ./s21_grep "$opt""$opt2" "$template" "$file" > ../common/test_myresult.txt  2> /dev/null

                    if diff -q ../common/test_liresult.txt ../common/test_myresult.txt >/dev/null; then
                        echo "SUCCESS!"
                        ((success_count++))
                    else
                        echo "FAIL!!!"
                        ((fail_count++))                
                    fi


                    echo "====================================================="
                fi
            done
        done 
    done
done

rm ../common/test_liresult.txt
rm ../common/test_myresult.txt
make clean > /dev/null

echo "================="
printf "%-7s : %-5s =\n" "TOTAL" "$total_count"
printf "%-7s : %-5s =\n" "SUCCESS" "$success_count"
printf "%-7s : %-5s =\n" "FAIL" "$fail_count"
echo "================="