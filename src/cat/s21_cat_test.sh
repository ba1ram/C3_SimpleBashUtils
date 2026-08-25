

make rebuild > /dev/null
clear > /dev/null

options=(" " "-b" "--number-nonblank" "-e" "-E" "-n" "--number" "-s" "--squeeze-blank" "-t" "-T")
files=("../common/test_1.txt" "../common/test_2.txt" "../common/pattern_1.txt" "../common/pattern_1.txt")

success_count=0
fail_count=0
total_count=0


for option in "${options[@]}"; do
    for file in "${files[@]}"; do

        ((total_count++))
        echo "cat '$option' '$file':"
        cat "$option" "$file" > ../common/test_liresult.txt 2> /dev/null
        echo "./s21_cat '$option' '$file':"
        ./s21_cat "$option" "$file" >../common/test_myresult.txt 2> /dev/null

        if diff -q ../common/test_liresult.txt ../common/test_myresult.txt >/dev/null; then
            echo "SUCCESS!"
            ((success_count++))
        else
            echo "FAIL!!!"
            ((fail_count++))       
        fi

        echo "====================================================="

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




