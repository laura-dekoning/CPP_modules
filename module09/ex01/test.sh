#!/bin/bash

# Gebruik:  ./test.sh            (draait ./RPN in deze map)
#           ./test.sh pad/RPN    (ander pad naar het programma)

RPN="${1:-./RPN}"

GREEN="\033[32m"
RED="\033[31m"
CYAN="\033[36m"
GREY="\033[90m"
RESET="\033[0m"

PASS=0
FAIL=0
ERRFILE=$(mktemp)

if [ ! -x "$RPN" ]; then
	echo -e "${RED}Kan $RPN niet vinden of niet uitvoeren. Eerst 'make' doen?${RESET}"
	exit 1
fi

# run_test "<expressie>" "<verwacht>" "<berekening/uitleg>"
# - verwacht een getal: dat getal moet op stdout staan, stderr leeg
# - verwacht "Error":   "Error" moet op stderr staan, stdout leeg
run_test()
{
	local expr="$1"
	local expected="$2"
	local calc="$3"
	local out err ok

	out=$("$RPN" "$expr" 2>"$ERRFILE")
	err=$(cat "$ERRFILE")

	if [ "$expected" = "Error" ]; then
		[ -z "$out" ] && [ "$err" = "Error" ] && ok=1 || ok=0
	else
		[ "$out" = "$expected" ] && [ -z "$err" ] && ok=1 || ok=0
	fi

	if [ $ok -eq 1 ]; then
		PASS=$((PASS + 1))
		printf "${GREEN}[OK]${RESET}   %-32s -> %-8s ${GREY}%s${RESET}\n" "\"$expr\"" "$expected" "$calc"
	else
		FAIL=$((FAIL + 1))
		printf "${RED}[FAIL]${RESET} %-32s -> %-8s ${GREY}%s${RESET}\n" "\"$expr\"" "$expected" "$calc"
		printf "       ${RED}stdout: '%s'   stderr: '%s'${RESET}\n" "$out" "$err"
	fi
}

echo -e "${CYAN}**** Voorbeelden uit het subject ****${RESET}"
run_test "8 9 * 9 - 9 - 9 - 4 - 1 +" "42"    "8*9=72, 72-9=63, 63-9=54, 54-9=45, 45-4=41, 41+1=42"
run_test "7 7 * 7 -"                 "42"    "7*7=49, 49-7=42"
run_test "1 2 * 2 / 2 * 2 4 - +"     "0"     "1*2=2, 2/2=1, 1*2=2, 2-4=-2, 2+(-2)=0"
run_test "(1 + 1)"                   "Error" "haakjes zijn geen geldige tokens"

echo -e "\n${CYAN}**** Basis: elke operator ****${RESET}"
run_test "3 4 +"                     "7"     "3+4=7"
run_test "9 8 -"                     "1"     "9-8=1 (a-b, niet b-a)"
run_test "8 9 -"                     "-1"    "8-9=-1, resultaat mag negatief"
run_test "2 3 *"                     "6"     "2*3=6"
run_test "8 2 /"                     "4"     "8/2=4"
run_test "7 2 /"                     "3"     "7/2=3.5, integer-deling rondt af naar 3"
run_test "0 7 - 2 /"                 "-3"    "0-7=-7, -7/2=-3.5, afronden richting 0 = -3"
run_test "5"                         "5"     "alleen een getal: resultaat is dat getal"

echo -e "\n${CYAN}**** Langere expressies ****${RESET}"
run_test "5 1 2 + 4 * + 3 -"         "14"    "1+2=3, 3*4=12, 5+12=17, 17-3=14"
run_test "2 3 4 * +"                 "14"    "3*4=12, 2+12=14"
run_test "9 9 * 9 * 9 * 9 * 9 *"     "531441" "9^6=531441, groter dan 10 mag"
run_test "  3   4   +  "             "7"     "extra spaties worden genegeerd"

echo -e "\n${CYAN}**** Deling door nul ****${RESET}"
run_test "1 0 /"                     "Error" "1/0"
run_test "0 0 /"                     "Error" "0/0"
run_test "1 2 2 - /"                 "Error" "2-2=0, daarna 1/0"

echo -e "\n${CYAN}**** Verkeerd aantal getallen/operators ****${RESET}"
run_test "1 +"                       "Error" "+ heeft 2 getallen nodig, er is er 1"
run_test "+"                         "Error" "operator zonder getallen"
run_test "1 2"                       "Error" "2 getallen over op de stack, geen operator"
run_test "1 2 + 3"                   "Error" "1+2=3, daarna staan er 2 waarden (3 en 3)"
run_test ""                          "Error" "lege expressie"
run_test "   "                       "Error" "alleen spaties"

echo -e "\n${CYAN}**** Ongeldige tokens ****${RESET}"
run_test "12 3 +"                    "Error" "12 is groter dan 9 (2 tekens)"
run_test "3 4+"                      "Error" "\"4+\" is 1 token van 2 tekens"
run_test "-1 2 +"                    "Error" "negatieve getallen als input mogen niet"
run_test "1.5 2 +"                   "Error" "geen decimalen"
run_test "a b +"                     "Error" "letters"
run_test "1 2 %"                     "Error" "% is geen ondersteunde operator"

echo -e "\n${CYAN}**** Argumenten ****${RESET}"
out=$("$RPN" 2>"$ERRFILE"); err=$(cat "$ERRFILE")
if [ -z "$out" ] && [ "$err" = "Error" ]; then
	PASS=$((PASS + 1)); echo -e "${GREEN}[OK]${RESET}   (geen argument)                     -> Error"
else
	FAIL=$((FAIL + 1)); echo -e "${RED}[FAIL]${RESET} (geen argument)  stdout: '$out'  stderr: '$err'"
fi
out=$("$RPN" "1 2 +" "3" 2>"$ERRFILE"); err=$(cat "$ERRFILE")
if [ -z "$out" ] && [ "$err" = "Error" ]; then
	PASS=$((PASS + 1)); echo -e "${GREEN}[OK]${RESET}   (twee argumenten)                   -> Error"
else
	FAIL=$((FAIL + 1)); echo -e "${RED}[FAIL]${RESET} (twee argumenten)  stdout: '$out'  stderr: '$err'"
fi

rm -f "$ERRFILE"

echo
if [ $FAIL -eq 0 ]; then
	echo -e "${GREEN}Alle $PASS tests geslaagd${RESET}"
else
	echo -e "${RED}$FAIL gefaald${RESET}, ${GREEN}$PASS geslaagd${RESET}"
	exit 1
fi