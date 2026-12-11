stty erase "^h"
umask 022
PATH=
export PATH
trap "" 1 2

while :
do
	/bin/echo 'which game? (? for list):'
	read x args || break
	case $x in
	\?)	/bin/echo 'You may select one of:

  arithmetic	simple arithmetic for children
  bcd		translate to obsolete data processing medium
  cal		gives calendar for arbitrary year (81 != 1981)
  eliza		consult your psychiatrist
  fish		card game for children
  hangman	guess word
  kalah		African game
  mm		mastermind
  quiz		several subjects
  reversi	sometimes called Othello

  rules xxx	gives rules for game xxx
';;
	rules)
		if /bin/test -z "$args"
		then
			/bin/echo 'rules for which game?'
			read args || break
		fi
		if /bin/test -r /usr/games/rules/$args.info
		then /bin/cat /usr/games/rules/$args.info
		else /bin/echo 'sorry, no rules for this game'
		fi;;
	?*)
		/bin/sh -c "trap 1 2; $x $args";;
	esac
done
exec /bin/true
