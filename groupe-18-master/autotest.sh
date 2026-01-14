#!/bin/bash
LINK=tests_case/

declare -A color=([green]="38;5;46m" [yellow]="38;5;226m" [cyan]="38;5;39m" [red]="38;5;9m")

echo -e "\e[${color[cyan]}Starting Output Tests\e[0m\n"     

test_filesName=()

# Init test file list
for i in $LINK*.o;do
    file=$(echo "$i" | cut -d '/' -f2)
    base_name=$(echo "$file" | sed 's/.o//g')
    test_filesName+=("$base_name")
    echo "Added test file : $base_name"
done

declare -A option=([h]="ELF file header" [S]="ELF sections header" [s]="ELF symbol table" [x]="Data Section (ALL)" [r]="Reimplantation Table") 

for opt in "${!option[@]}";do
    echo -e "\e[${color[cyan]}Testing \e[${color[yellow]}${option[$opt]}\e[0m"
    for file_name in "${test_filesName[@]}";do
        # echo $file_name
        if [ ! -f  $LINK$file_name.o ];then
            echo "File is missing : $LINK$file_name.o"
            exit 1
        fi
        origine="${LINK}${opt}_$file_name"
        file_out="${LINK}${opt}_$file_name.out"
        path_toFile="${LINK}${file_name}.o"
        if [ $opt = 'x' ];then
            origine="${LINK}${opt}"ALL_"$file_name"
            ./test "-a" $path_toFile > $file_out
        else
            origine="${LINK}${opt}_$file_name"
            ./test "-$opt" $path_toFile > $file_out
        fi
        diff -w -B $file_out $origine &>/dev/null
        cmp_res=$?
        if [ $cmp_res -eq 0 ];then
            echo -e "[\e[${color[green]}OK\e[0m] $file_name"
        elif [ $cmp_res -eq 1 ];then
            echo -e "[\e[${color[red]}ERROR\e[0m] $file_name"
        else
            echo -e "[\e[${color[orange]}CMP TROUBLE\e[0m] --> Comparison between $file_out and $origine FAILED !"
        fi
    done
done

rm $LINK*.out 

echo -e "\n\e[${color[cyan]}Running Valgrind Memory Tests\e[0m\n"
for opt in "${!option[@]}";do
    echo -e "\e[${color[cyan]}Memory check for \e[${color[yellow]}${option[$opt]}\e[0m"
    for file_name in "${test_filesName[@]}";do
        path_toFile="${LINK}${file_name}.o"
        valgrind_out="${LINK}${opt}_${file_name}.valgrind"
        if [ $opt = 'x' ];then
            valgrind --leak-check=full --error-exitcode=1 --track-origins=yes \
            ./test "-a" $path_toFile &> $valgrind_out
        else
            valgrind --leak-check=full --error-exitcode=1 --track-origins=yes \
            ./test "-$opt" $path_toFile &> $valgrind_out
        fi
            valgrind_res=$?
        if [ $valgrind_res -eq 1 ] || ! grep -q "ERROR SUMMARY: 0 errors" $valgrind_out; then
            echo -e "[\e[${color[red]}MEMORY ERROR\e[0m] $file_name"
        else
            echo -e "[\e[${color[green]}OK\e[0m] $file_name"
        fi
    done
done

rm -f $LINK*.valgrind
