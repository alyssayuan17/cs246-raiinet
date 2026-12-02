#!/bin/bash
# Script to sanity check RNG pertaining
#   to spawn numbers in routes

ENCFILE="encounters.txt"
#POKEMON="Liepard Trubbish Minccino Gothita"
POKEMON="Herdier Timburr Minccino Vanillite"

# Usage: count <name> 
#   returns how many of <name> in file / 2
#   because the name gets printed twice by ./ps
# Example: count Liepard
count() {
    ret=$(egrep "${1}" ${ENCFILE} | wc -l)
    ret=$(( ${ret} / 2 ))
    echo "There were ${ret} ${1} encounters"
}

if [ -e ${ENCFILE} ]; then
    rm ${ENCFILE}
fi

# Run ./ps 1000 times
for (( i=0; i < 1000; ++i )); do
    ./ps >> ${ENCFILE}
done

for poke in ${POKEMON}; do
    count ${poke}
done
