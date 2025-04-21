#!/bin/bash
BOOKMYROOM="./bookmyroom"
rm -f ./*.dat

okayesno()
{
    echo -n "OK? (j/n)"
    read -r ok
    if [ "$ok" \= "n" ]; then
        echo "Error in Test $1" >>protocol.txt
    fi
}


check_interactive()
{
	testno=$1
	expect=$2
	cmd=$3
	errmsg=$4
    received=$(${cmd})
	echo "*********************************************"
	echo "** $testno Expected:"
	echo "$expect"
	echo "** $testno Found:"
	echo "$received"
	echo "*********************************************"
	okayesno "$testno $errmsg"
}

check_noninteractive()
{
	testno=$1
	expect=$2
	cmd=$3
	errmsg=$4
    received=$($cmd)
	echo "$received" >__received.txt
	echo "$expect">__expected.txt
    difference=$(diff -b __received.txt __expected.txt)
	rm -f __received.txt __expected.txt	
	if [ "$difference" ] ; then
		echo "*********************************************"
		echo "** $testno: Descrepancies:"
		echo "$difference"
		echo "*********************************************"
		okayesno "$testno $errmsg"
	fi
}


check=check_interactive

for i in "$@"
do
case $i in
    -n|--noninteractive)
	check=check_noninteractive
    shift # past argument
    ;;
    -i|--interactive)
	check=check_interactive
    shift # past argument
    ;;
    --default)
    shift # past argument with no value
    ;;
    *)
          # unknown option
    ;;
esac
done


echo "*********************************************"
echo "**               Roommantest               **"
echo "*********************************************"
sleep 1

echo "*********************************************"
echo "**       0    RTFM-Nachricht               **"
echo "*********************************************"
rtfm=$(${BOOKMYROOM})
if [ -z "$rtfm" ] ; then
	echo "*********************************************"
	echo "** 0 Expected:"
	echo "RTFM message"
	echo "** $testno Found:"
	echo "*NOTHING* -> Fatal"
	echo "*********************************************"
	okayesno "0 Fatal:No_RTFM"
	exit
fi

echo "*********************************************"
echo "**       1    Normal Usage                 **"
echo "*********************************************"

$BOOKMYROOM -n gebaeude1 129 82
$BOOKMYROOM -n BCN 421 22
$BOOKMYROOM -n HOST HOST
$BOOKMYROOM -n BCN 331 50

testno="1.1"
read -r -d '' expect <<'EOF'
Building                        Name                            Capacity Reservation
gebaeude1                       129                                   82        0
BCN                             421                                   22        0
HOST                            HOST                                  10        0
BCN                             331                                   50        0
EOF
cmd="$BOOKMYROOM -l"
$check "$testno" "$expect" "$cmd" "-l Error"


testno="1.2"
read -r -d '' expect <<'EOF'
Building                        Name                            Capacity Reservation
BCN                             421                                 22        0
BCN                             331                                 50        0
EOF
cmd="$BOOKMYROOM -l BCN"
$check "$testno" "$expect" "$cmd" "-l Name Error"


testno="1.3.1"
expect="Updated room capacity for room 129 in building gebaeude1 to 72"
cmd="$BOOKMYROOM -c gebaeude1 129 72"
$check "$testno" "$expect" "$cmd" "-f Error"

testno="1.3.2"
read -r -d '' expect <<'EOF'
Building                        Name                            Capacity Reservation
gebaeude1                       129                                 72        0
EOF
cmd="$BOOKMYROOM -l gebaeude1"
$check "$testno" "$expect" "$cmd" "-f Error"


testno="1.4"
read -r -d '' expect <<'EOF'
Made reservation for room 421 in building BCN for the default duration of 90 minutes.
EOF
cmd="$BOOKMYROOM -t BCN 421"
$check "$testno" "$expect" "$cmd" "-s Error"

testno="1.5"
read -r -d '' expect <<'EOF'
Room HOST in building HOST deleted
EOF
cmd="$BOOKMYROOM -d HOST HOST"
$check "$testno" "$expect" "$cmd" "-d Name Error"


testno="1.6"
read -r -d '' expect <<'EOF'
Building                        Name                            Capacity Reservation
gebaeude1                       129                                 72        0
BCN                             421                                 22       90 
BCN                             331                                 50        0
EOF
cmd="$BOOKMYROOM -l"
$check "$testno" "$expect" "$cmd" "-l nach löschen -> Error"


echo "*********************************************"
echo "**       2    Falsche Kommandos            **"
echo "*********************************************"

sleep 1

testno="2.1"
expect="$rtfm"
cmd="$BOOKMYROOM"
$check "$testno" "$expect" "$cmd" "no option -> no error"


testno="2.2"
expect="$rtfm"
cmd="$BOOKMYROOM -a"
$check "$testno" "$expect" "$cmd" "invalid option -> no error"


testno="2.3"
expect="$rtfm"

cmd="$BOOKMYROOM -l blah blubb"
$check "$testno" "$expect" "$cmd" "-l too many args -> no error"


testno="2.4"
expect="$rtfm"

cmd="$BOOKMYROOM -n blah ratz 22 fatz"
$check "$testno" "$expect" "$cmd" "-n too many args -> no error"


testno="2.5"
expect="$rtfm"
cmd="$BOOKMYROOM -n blah"
$check "$testno" "$expect" "$cmd" "-n too little args -> no error"


testno="2.6"
expect="$rtfm"
cmd="$BOOKMYROOM -n"
$check "$testno" "$expect" "$cmd" "-n no args -> no error"


testno="2.7"
expect="$BOOKMYROOM: Not a number: fatz"
cmd="$BOOKMYROOM -n blah ratz fatz"
$check "$testno" "$expect" "$cmd" "-n no number -> no error"


testno="2.8"
expect="$rtfm"
cmd="$BOOKMYROOM -c blah ratz 22 fatz"
$check "$testno" "$expect" "$cmd" "-c too many args -> no error"


testno="2.9"
expect="$rtfm"
cmd="$BOOKMYROOM -c blah ratz"
$check "$testno" "$expect" "$cmd" "-c too little args -> no error"


testno="2.10"
expect="$rtfm"
cmd="$BOOKMYROOM -c blah"
$check "$testno" "$expect" "$cmd" "-c too little args -> no error"


testno="2.11"
expect="$rtfm"
cmd="$BOOKMYROOM -c"
$check "$testno" "$expect" "$cmd" "-c no args -> no error"


testno="2.12"
expect="$BOOKMYROOM: Not a number: fatz"
cmd="$BOOKMYROOM -c blah ratz fatz"
$check "$testno" "$expect" "$cmd" "-c no number -> no error"


testno="2.13"
expect="$rtfm"
cmd="$BOOKMYROOM -t blah ratz fatz"
$check "$testno" "$expect" "$cmd" "-s too many args -> no error"


testno="2.14"
expect="$rtfm"
cmd="$BOOKMYROOM -t blah"
$check "$testno" "$expect" "$cmd" "-s too little args -> no error"


testno="2.15"
expect="$rtfm"
cmd="$BOOKMYROOM -t"
$check "$testno" "$expect" "$cmd" "-s no args -> no error"


testno="2.16"
expect="$rtfm"
cmd="$BOOKMYROOM -r"
$check "$testno" "$expect" "$cmd" "-s no args -> no error"


testno="2.17"
expect="$rtfm"
cmd="$BOOKMYROOM -r blah"
$check "$testno" "$expect" "$cmd" "-s too little args -> no error"


testno="2.18"
expect="$rtfm"
cmd="$BOOKMYROOM -r blah ratz"
$check "$testno" "$expect" "$cmd" "-s too little args -> no error"


testno="2.19"
expect="$BOOKMYROOM: Not a number: fatz"
cmd="$BOOKMYROOM -r blah ratz fatz"
$check "$testno" "$expect" "$cmd" "-c no number -> no error"


testno="2.20"
expect="$rtfm"
cmd="$BOOKMYROOM -d blah ratz fatz"
$check "$testno" "$expect" "$cmd" "-d too many args -> no error"

testno="2.21"
expect="$rtfm"
cmd="$BOOKMYROOM -d blah"
$check "$testno" "$expect" "$cmd" "-s too little args -> no error"

testno="2.22"
expect="$rtfm"
cmd="$BOOKMYROOM -d"
$check "$testno" "$expect" "$cmd" "-b no args -> no error"


echo "*********************************************"
echo "**      3    Datenbezogene Tests           **"
echo "*********************************************"

sleep 1

testno="3.1"
expect="No rooms matching criteria found"
cmd="$BOOKMYROOM -l bahnhof"
$check "$testno" "$expect" "$cmd" "-l unknown building -> no error"


testno="3.2.1"
expect="Made reservation for room 331 in building BCN for the default duration of 90 minutes."
cmd="$BOOKMYROOM -t BCN 331"
$check "$testno" "$expect" "$cmd" "-t Error"

testno="3.2.2"
expect="Cleared reservation for room 331 in building BCN."
cmd="$BOOKMYROOM -t BCN 331"
$check "$testno" "$expect" "$cmd" "-t Error"

testno="3.2.3"
expect="Prolonged reservation for room 331 in building BCN to 2 minutes."
cmd="$BOOKMYROOM -r BCN 331 2"
$check "$testno" "$expect" "$cmd" "-t Error"

testno="3.2.4"
expect="Room 129 in building gebaeude1 deleted"
cmd="$BOOKMYROOM -d gebaeude1 129"
$check "$testno" "$expect" "$cmd" "-d Name Error"

testno="3.2.5"
expect="Room 421 in building BCN deleted"
cmd="$BOOKMYROOM -d BCN 421"
$check "$testno" "$expect" "$cmd" "-d Name Error"

testno="3.2.6"
expect="Room 331 in building BCN deleted"
cmd="$BOOKMYROOM -d BCN 331"
$check "$testno" "$expect" "$cmd" "-d Name Error"

testno="3.2.7"
expect="No rooms matching criteria found"
cmd="$BOOKMYROOM -l"
$check "$testno" "$expect" "$cmd" "-l no rooms, but displaying"

testno="3.3.1" 
expect="Done!"
cmd="$BOOKMYROOM -n gebaeude4 110"
$check "$testno" "$expect" "$cmd" "-n Error"

testno="3.3.2" 
expect="In function roomman_create_room(): Error: the room already exists"
cmd="$BOOKMYROOM -n gebaeude4 110"
$check "$testno" "$expect" "$cmd" "-n room already exists -> no error"

testno="3.4.1"
expect="Done!"
cmd="$BOOKMYROOM -n HOST HOST"
$check "$testno" "$expect" "$cmd" "-n doesn't work"

testno="3.4.2"
expect="Done!"
cmd="$BOOKMYROOM -n BCN 331"
$check "$testno" "$expect" "$cmd" "-n doesn't work"

testno="3.5.1"
expect="In function roomman_create_room(): Error: the room already exists"
cmd="$BOOKMYROOM -n HOST HOST"
$check "$testno" "$expect" "$cmd" "-n room already exists -> no error"

testno="3.5.2"
expect="In function roomman_create_room(): Error: the room already exists"
cmd="$BOOKMYROOM -n BCN 331"
$check "$testno" "$expect" "$cmd" "-n room already exists -> no error"

testno="3.6" 
expect="In function roomman_lookup(): Error: Room not found"
cmd="$BOOKMYROOM -c bahnhof schalter 1"
$check "$testno" "$expect" "$cmd" "-c unknown building -> no error"


testno="3.7 Expected: "
expect="In function roomman_lookup(): Error: Room not found"
cmd="$BOOKMYROOM -t bahnhof schalter"
$check "$testno" "$expect" "$cmd" "-s unknown room -> no error"

testno="3.8"
expect="In function roomman_lookup(): Error: Room not found"
cmd="$BOOKMYROOM -d bahnhof schalter"
$check "$testno" "$expect" "$cmd" "-d unknown room -> no error"


echo "*********************************************"
echo "**      4   zu lange Namen                 **"
echo "*********************************************"

sleep 1

testno="4.1"
expect="In function roomman_directory(): Error: the specified name is too long"
cmd="$BOOKMYROOM -l abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi"
$check "$testno" "$expect" "$cmd" "-l long name -> no error"


testno="4.2"
expect="In function roomman_create_room(): Error: the specified name is too long"
cmd="$BOOKMYROOM -n abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi"
$check "$testno" "$expect" "$cmd" "-n two long names -> no error"


testno="4.3"
expect="In function roomman_create_room(): Error: the specified name is too long"
cmd="$BOOKMYROOM -n abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi gebaeude4_110"
$check "$testno" "$expect" "$cmd" "-n one long name -> no error"


testno="4.4"
expect="In function roomman_create_room(): Error: the specified name is too long"
cmd="$BOOKMYROOM -n BCN abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi" 
$check "$testno" "$expect" "$cmd" "-n one long name -> no error"


testno="4.5"
expect="In function roomman_lookup(): Error: the specified name is too long"
cmd="$BOOKMYROOM -c abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi 234"
$check "$testno" "$expect" "$cmd" "-c two long names -> no error"

testno="4.5"
expect="In function roomman_lookup(): Error: the specified name is too long"
cmd="$BOOKMYROOM -c abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi gebaeude4_110 567"
$check "$testno" "$expect" "$cmd" "-c one long name -> no error"

testno="4.6"
expect="In function roomman_lookup(): Error: the specified name is too long"
cmd="$BOOKMYROOM -t BCN abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi"
$check "$testno" "$expect" "$cmd" "-t one long name -> no error"

testno="4.7"
expect="In function roomman_lookup(): Error: the specified name is too long"
cmd="$BOOKMYROOM -t abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi"
$check "$testno" "$expect" "$cmd" "-t two long names -> no error"

testno="4.7"
expect="In function roomman_lookup(): Error: the specified name is too long"
cmd="$BOOKMYROOM -d abcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghiabcdefghi gebaeude4_110"
$check "$testno" "$expect" "$cmd" "-s one long name -> no error"
