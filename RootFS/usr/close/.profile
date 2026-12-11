trap 'kill -9 0' 2 3
case `who | wc -l` in *\ 1 ) ;;
                      *    ) echo 'There are still users logged in; shutdown cancelled.'
                             kill -9 $$
                             ;;
esac
set /usr/spool/lpd/*
case "$*" in '/usr/spool/lpd/*' ) ;;
             * ) echo -n 'There are still files to print; please, tell me what to do :
		a) continue shutting down ( keep printout for next startup).
		b) cancel shutdown.
		c) wait until printout is ready, then shutdown.
			your wish is my command - '
		 read x
		 case $x in a ) ;;
		            b ) kill -9 $$
				;;
			    c ) while test -f /usr/spool/lpd/*
				do
				sleep 10
				done
				;;
			    * ) echo 'Sorry ?! Shutdown cancelled.'
				kill -9 $$
				;;
		 esac
esac
echo 'Shutting down !'
>/etc/down_used
sync;sync
kill -3 1
