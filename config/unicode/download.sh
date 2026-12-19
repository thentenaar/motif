#!/bin/sh

set -eu

set -- \
"uca/allkeys.txt"                      \
"ucd/DerivedCoreProperties.txt"        \
"ucd/DerivedNormalizationProps.txt"    \
"ucd/CompositionExclusions.txt"        \
"ucd/UnicodeData.txt"                  \
"ucd/extracted/DerivedNumericType.txt" \
"ucd/extracted/DerivedLineBreak.txt"   \
"ucd/auxiliary/WordBreakProperty.txt"  \
"ucd/emoji/emoji-data.txt"

VERSION=18.0.0
REDIRECT=0
DLOPTS=

if [ "x$(which wget)" != "x" ]
then
	DL=$(which wget)
elif [ "x$(which curl)" != "x" ]
then
	DL=$(which curl)
	REDIRECT=1
	DLOPTS="-s"
elif [ "x$(which GET)" != "x" ]
then
	DL=$(which GET)
	REDIRECT=1
elif [ "x$(which lwp-download)" != "x" ]
then
	DL=$(which lwp-download)
	REDIRECT=1
elif [ "x$(which lwp-request)" != "x" ]
then
	DL=$(which lwp-request)
	REDIRECT=1
else
	echo "ERROR: Expected wget, curl, or LWP to be available"
	exit 1
fi

for f in $@
do
	if [ -f ${f} ]
	then
		rm -f ${f}
	fi

	echo "Downloading ${f}"
	if [ $REDIRECT -eq 0 ]
	then
		${DL} ${DLOPTS} https://www.unicode.org/Public/${VERSION}/${f}
	else
		${DL} ${DLOPTS} https://www.unicode.org/Public/${VERSION}/${f} > $(basename ${f})
	fi
done

