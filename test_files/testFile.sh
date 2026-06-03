#!/bin/bash

viruses=$1
countries=$2
numlines=$3
duplicates=$4

#choose randomly from these letters to shape the name/surname
chars=abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ	

virus_counter=-1
countries_counter=-1
count=0

declare -a varray
declare -a carray
declare -A idArray
declare -A dup_counter
declare -A dataArray
declare -i nofLines
declare -i dup

#read lines from the virus file
while read line; do
varray+=($line)
virus_counter=$((virus_counter+1))
done < $viruses

#read lines from the countries file
while read line; do
carray+=($line)
countries_counter=$((countries_counter+1))
done < $countries

#check arguments for number of lines and duplicates
nofLines=$numlines
dup=$duplicates

#choose randomly a number till 10.000(id'c characters are 1~4)
for ((i=0; i<$nofLines; i++))
do
	id=""
	count=0
	id+=$((1+$RANDOM % 10000))
	for var in "${!idArray[@]}"
	do
		if [[ var -eq id ]]; then
			if [[ dup -eq 0 ]]; then
				i=$(($i-1))
			else
				count=$((${idArray[$id]}+1))
				idArray[$id]=$count
			fi
			continue 2
		fi
	done
	
	idArray[$id]=$count
done 

#choose randomly how many chars will be teh strings for name and surname
for var in "${!idArray[@]}"
do	
	data=""
	nofchars=$(($RANDOM%10 + 3))	#(rand() % (upp_bound - low_bound +1)) + low_bound;
	name=""
	for ((i=0; i<$nofchars; i++))
	do
		name+=${chars:RANDOM%${#chars}:1}	#choose randomly as many characters as needed from all the letters
	done

	data+=$name
	data+=" "

	nofchars=$(($RANDOM%10 + 3))	#(rand() % (upp_bound - low_bound +1)) + low_bound;
	surname=""
	for ((i=0; i<$nofchars; i++))
	do
		surname+=${chars:RANDOM%${#chars}:1}
	done
	data+=$surname
	data+=" "

	#choose randomly a country and age(between 1 and 120)
	#choose randomly a date
	data+=${carray[1+$RANDOM%$countries_counter]}
	data+=" "
	data+=$((1+ $RANDOM%120))
	data+=" "
	data+=${varray[1+$RANDOM%$virus_counter]}
	data+=" "
	if [[ $(($RANDOM%2)) -eq 1 ]]; then
		data+="YES"
		data+=" "
		data+=$((1+ $RANDOM%30))
		data+="-"
		data+=$((1+ $RANDOM%12))
		data+="-"
		data+=$((2010 + $RANDOM%11))
	else
		data+="NO"
	fi
	data+=" "
	k=${idArray[$var]}
	k+=","
	k+=$var
	dataArray[$k]=$data	#combine all the strings and put them in an array
done

touch citizenRecordsFile	#make the file, write all the elements of the array
test_file=./citizenRecordsFile

if [ -e $test_file ]; then
	
	for key in "${!dataArray[@]}"
	do 
		ID=$(echo $key | cut -d',' -f2)
		echo "$ID ${dataArray[$key]}" >> $test_file
	done
fi
