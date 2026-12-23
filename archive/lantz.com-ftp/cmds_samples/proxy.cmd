TNOS ProxyMail

Opening the TNOS ProxyMail data file
~i0?0 masterproxy
~o spool/proxy.tmp
~g allproxy
~
~
~l masterproxy
~o spool/proxy.dat
~l allproxy
~ If found the file, goto the main loop
~y mainloop
File "spool/proxy.dat" not found. Ending TNOS ProxyMail...
~x

~ This is the main loop of TNOS ProxyMail
~ It reads the data file until it finds the beginning of the next record
~
~ The format of the record is:
~        [name]
~        (password)       <- this is an optional line, if no pword is needed
~        areaname
~        ......
~        lastareaname
~ 
~l mainloop
~ Read one line into string variable 1
~r 1
~e endofmainfile
~ make a new string (2) from string 1, starting at pos 0 for len of 1
~p 2 1 0 1
~ compare this first char to a "#", if so, skip the comment
~a 4 #
~c 2 4 mainloop
~ compare this first char to a "[", if so, process it
~a 4 [
~c 2 4 doentry
~ else, skip this and get next line
~g mainloop


~ We now have the beginning of an entry. The name is in ~1 enclosed in []
~l doentry
~ get the size of the string, including the []'s, place size in ~i1
~z 1 1
~ adjust for the "[]" characters
~i1-2
~ set string variable 9 to the user name
~p 9 1 1 ~i1
ProxyMail user '~9' found....
~ create the header for the mail data file
~$ scripts/opennew.scr
~
~l pwloop
~ Now we need to look to see if there is a password given here
~ save the current file position, in case there is none
~i4=~p
~ read a line
~r 1
~e endofmainfile
~ make a new string (2) from string 1, starting at pos 0 for len of 1
~p 2 1 0 1
~ compare this first char to a "#", if so, skip the comment
~a 4 #
~c 2 4 pwloop
~ compare this first char to a "(", if so, get the password
~a 4 (
~c 2 4 getpwd
~ else, we are ready to go
~ First, set password to 'proxymail'
~a 8 proxymail
~ then seek back to this line, for "processit"
~sp 4
~g processit
~
~
~ Process the password....
~l getpwd
~ get the size of the string, including the ()'s, place size in ~i1
~z 1 1
~ adjust for the "()" characters
~i1-2
~ set string variable 8 to the password
~p 8 1 1 ~i1
Password '~8' found for ~9...
~
~
~ Now we are ready to ProxyMail the user's desired areas
~l processit
~ save position, in case we are done...
~i2=~p
~ read a line
~r 1
~e processdone
~ make a new string (2) from string 1, starting at pos 0 for len of 1
~p 2 1 0 1
~ compare this first char to a "#", if so, skip the comment
~a 4 #
~c 2 4 processit
~ compare this first char to a "[", if so, we are done with this entry
~a 4 [
~c 2 4 processdone
~ check for a blank line, if so, skip it
~z 1 1
~i1?0 processit
~ otherwise, we are looking at a command, copy it to string 7
~a 7 ~1
~
~
~= 1
~y alreadyconnected
Connecting to 127.0.0.1
~ Connecting to tbars

~( 1 tel 127.0.0.1
~ ~( 1 c 2m tbars k0zxf-4 813105
~n notconnected
~# 0
~$ scripts/waitprmp.scr
~# 0
~= 1
~n notconnected
BBS Connection complete.....
~g alreadyconnected


~l notconnected
Can't connect to 127.0.0.1
~ Can't connect via ax25 to tbars!

TNOS ProxyMail Aborted!
~x


~l alreadyconnected
~ In calling getproxy.scr, the following variables are passed.....
~         ~7 areaname
~         ~8 password
~         ~9 username
~ Stream 1 is set to the BBS connection stream
Adding listing of command '~7'...
~$ scripts/getproxy.scr
~# 0
~ see if still connected.....
~= 1
~n huh
~ now we see if there are more....
~g processit
~
~


~l processdone
All areas complete!
~ seek back to the beginning of this line
~sp 2
~ If we are connected (which we SHOULD be) disconnect
~= 1
~n huh
~# 1
bye
~ ~) 1
~l waitdisc
~ dummy read, bit bucket......
~v 1
~ are we connected - the above ~v senses this condition, so it IS required
~= 1
~y waitdisc

~# 0

~l huh
~ now it's time to send the mail message to the user
Mailing ProxyMail results to ~9

~d ~9 scripts/proxy.tmp
~ Go back for more
~g mainloop



~ Normal endoffile - all done
~l endofmainfile
End of file - ProxyMail complete!
