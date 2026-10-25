#!/usr/bin/env bash
#
# check.sh: play the scripts of dos/keys on LBA2.DOS, then on our build.
#
#     dos/check.sh [-c] [exe]
#
# exe is build/dos-386-watcom-fixes/lba2.dos unless given: the build of
# LBA2.DOS's code is the CD's byte for byte, and the fixes' build departs
# from it. Each program plays, in DOSBox under tools/xkeys:
#
#     newgame    a new game, which the first start begins: the
#                introduction passed, Zoe's dialogue, the first scene
#     saveload   the inventory, the behaviour menu, a save made from the
#                menu, that save loaded from the menu
#     options    the options, a switch turned
#     quit       quitting from the menu
#
# The waits of the scripts compare the screen, in areas where nothing
# moves, with $LBA2TMP/cap/ref, which the first run of LBA2.DOS makes when
# it is empty, each wait shooting the screen at its timeout (tools/xkeys):
# presents, the bumper, has passed by then, and its reference,
# cap/ref/presents.png, is a screenshot of the bumper made apart. Our
# build's waits find the original's screens. A wait that fails stops the
# check. What each run saw goes to $LBA2TMP/cap/check/{orig,ours}. -c
# compares what is there without playing.
#
# Then, for each screen, the share of its pixels that differ between the
# two (where something moves: a menu's selected entry, Zoe walking, a fade
# caught a frame apart), and whether the two saves hold the same game
# (tools/savecmp.py). The status is 1 for a screen missing on one side or
# saves that differ. A share of pixels is the reader's to judge.
#
# LBA2TMP is ../lba2-tmp beside the tree unless set.

set -Eeuo pipefail

DOS=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
REPO=$(cd -- "$DOS/.." && pwd)
LBA2TMP=${LBA2TMP:-$(cd -- "$REPO/.." && pwd)/lba2-tmp}
export LBA2TMP
TOOLS=$REPO/tools
compare=
if [[ ${1:-} == -c ]]; then
	compare=1
	shift
fi
exe=${1:-$REPO/build/dos-386-watcom-fixes/lba2.dos}
out=$LBA2TMP/cap/check
ref=$LBA2TMP/cap/ref
run=$LBA2TMP/dos/run/LBA2

[[ -n $compare || -e $exe ]] || { echo "check.sh: no $exe" >&2; exit 1; }
mkdir -p "$ref"

# play who script dosrun-options...
play() {
	local who=$1 s=$2
	shift 2
	echo "$who $s"
	if ! "$TOOLS/xkeys" -o "$out/$who/$s" -r "$ref" "$DOS/keys/$s.keys" \
		"$TOOLS/dosrun" -q "$@" > "$out/$who/$s.log" 2>&1; then
		grep -P '^\S+\t[0-9.]+' "$out/$who/$s.log" >&2 || true
		echo "check.sh: $who $s failed; see $out/$who/$s.log" >&2
		exit 1
	fi
	grep -P '^\S+\t[0-9.]+' "$out/$who/$s.log" | sed 's/^/	/' || true
	# a wait LBA2.DOS slept through for want of a reference gives it one
	if [[ $who == orig ]]; then
		awk '$1 == "wait" { print $2 }' "$DOS/keys/$s.keys" | while read -r w; do
			[[ -e $ref/$w.png ]] || cp "$out/$who/$s/$w.png" "$ref/"
		done
	fi
}

for who in orig ours; do
	[[ -n $compare ]] && break
	e=()
	[[ $who == ours ]] && e=(-e "$exe")
	rm -rf "${out:?}/$who"
	mkdir -p "$out/$who"

	play "$who" newgame "${e[@]}"
	play "$who" saveload "${e[@]}"
	cp "$run"/SAVE/S*.LBA "$out/$who/saveload/"
	play "$who" options "${e[@]}"
	play "$who" quit "${e[@]}"
done

bad=
echo
echo "screens, the share of pixels that differ"
for f in "$out"/orig/*/*.png; do
	rel=${f#"$out"/orig/}
	g=$out/ours/$rel
	if [[ -e $g ]]; then
		r=$(magick "$f" "$g" -compose difference -composite -colorspace gray \
			-threshold 0 -format '%[fx:mean*100]' info:)
		r=$(printf '%.2f%%' "$r")
	else
		r=missing
		bad=1
	fi
	printf '\t%s\t%s\n' "${rel%.png}" "$r"
done

echo
if python3 -I "$TOOLS/savecmp.py" "$out"/orig/saveload/S*.LBA "$out"/ours/saveload/S*.LBA; then
	echo "saves: the same game"
else
	echo "saves: differ"
	bad=1
fi
[[ -z $bad ]]
