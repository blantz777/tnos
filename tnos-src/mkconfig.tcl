#!/usr/bin/tcl -f

set NOSDIR "/nos"

set RELEASE "2.02"
set TAB1 16
set TAB2 8
proc tabit {flag {size 0}} {
	global fdh TAB1
	if {$size == 0} {
		set size $TAB1
	}
	set num [expr "($size - [string length $flag] + 7) / 8"]
	for {set cnt 0} {$cnt < $num} {incr cnt} {
		puts -nonewline $fdh "\t"
	}
}
proc doindent {indent} {
	for {set cnt 0} {$cnt < $indent} {incr cnt} {
		puts -nonewline "  "
	}
}
proc setbool {indent description flag value} {
	puts "* $description ($flag) $value"
	bool2 $indent "$description" "$flag" "$value"
}
proc bool2 {indent description flag value} {
	global fdh fdc $flag
	puts $fdc "set $flag $value"
	if {$value == "y"} {
		puts -nonewline $fdh "#define $flag"
	} else {
		puts -nonewline $fdh "#undef  $flag"
	}
	tabit $flag
	puts $fdh "1\t/* $description */"
	global $flag
	set $flag $value
}

proc bool {indent description flag {default "y"}} {
	global fdh fdc $flag
	set choices "Y/n"
	if {[info exists $flag]} {
		set default "[set $flag]"
	}
	if {$default != "y"} {
		set choices "y/N"
	}
	set done 0
	while {$done == 0} {
		readln $indent "$description ($flag) \[$choices] " "$default"
		set ans [string tolower $ans]
		if {$ans == "y" || $ans == "n"} {
			set done 1
		} else	{
			puts ">> Enter either 'y' or 'n'....."
		}
	}
	bool2 $indent "$description" "$flag" "$ans"
}

proc comment {description} {
	global fdh fdc
	# output to screen
	puts "\n*\n* $description\n*"
	puts $fdc "\n#\n# $description\n#"
	puts $fdh "\n/*\n * $description\n */"
}

proc commentstart {description} {
	global fdh fdc
	# output to screen
	puts "\n*\n* $description"
	puts $fdc "\n#\n# $description"
	puts $fdh "\n/*\n * $description"
}

proc commentlocal {description} {
	# output to screen
	puts "* $description"
}

proc commentmiddle {description} {
	global fdh fdc
	# output to screen
	puts "* $description"
	puts $fdc "# $description"
	puts $fdh " * $description"
}

proc commentend {description} {
	global fdh fdc
	# output to screen
	puts "* $description\n*"
	puts $fdc "# $description\n#"
	puts $fdh " * $description\n */"
}

proc readln {indent prompt {default ""}} {
	upvar ans ans
	global AUTOMATIC
	doindent $indent
	puts -nonewline "$prompt"
	if {$AUTOMATIC == 0} {
		set ans [gets stdin]
		if {$ans == ""} {
			set ans $default
		}
	} else {
		set ans $default
		puts "$ans"
	}
}

proc number {indent description flag {default ""}} {
	global fdh fdc $flag TAB2
	set prompt "$description ($flag) "
	if {[info exists $flag]} {
		set default "[set $flag]"
	}
	if {$default != ""} {
		set prompt "${prompt}\[$default] "
	}
	readln $indent "$prompt" "$default"
	puts $fdc "set ${flag} $ans"
	puts -nonewline $fdh "#define $flag"
	tabit $flag
	puts -nonewline $fdh "$ans"
	tabit $ans $TAB2
	puts $fdh "/* $description */"
	set $flag $ans
}

proc label {indent description flag {default ""}} {
	global fdh fdc $flag TAB2
	set prompt "$description ($flag) "
	if {[info exists $flag]} {
		set default "[set $flag]"
	}
	if {$default != ""} {
		set prompt "${prompt} \[$default] "
	}
	readln $indent "$prompt" "$default"
	puts $fdc "set ${flag} $ans"
	puts -nonewline $fdh "#define $flag"
	tabit $flag
	puts -nonewline $fdh "\"$ans\""
	tabit "\"$ans\"" $TAB2
	puts $fdh "/* $description */"
	set $flag $ans
}

set CONFIG ${NOSDIR}/etc/config.cfg
set CONFIG_OLD ${NOSDIR}/etc/config.old
set TMPCONFIG tmpconf
set CONFIG_H config.h
set TMPCONFIG_H tmpconf.h
set CONFIG_IN config.in

#
# Open the output files
#
set fdc [open $TMPCONFIG w]
puts $fdc "#\n# Automatically generated config file: don't edit\n#"

set fdh [open $TMPCONFIG_H w]
puts $fdh "#ifndef _CONFIG_H\n#define _CONFIG_H\n"
puts $fdh "/*\n * Automatically generated C config file: don't edit\n */"

catch {source $CONFIG}

set AUTOMATIC 0
if {[info exists argv] == 1 && [lindex $argv 0] == "auto"} {
	set AUTOMATIC 1
	if {[llength $argv] > 1} {
		catch {source [lindex $argv 1]}
	}
}

source $CONFIG_IN

puts $fdc "\n# configuration complete..."
close $fdc
puts $fdh "\n\n#include \"config.chk\"\n\n#endif\t/* _CONFIG_H */"
close $fdh

if {[info exists ISUNIX] == 1 && $ISUNIX == "y"} {
	catch {exec mv -f $CONFIG $CONFIG_OLD}
	exec mv -f $TMPCONFIG $CONFIG
	exec mv -f $TMPCONFIG_H $CONFIG_H
} else {
	regsub -all "/" $CONFIG "\\" temp
	set CONFIG $temp
	regsub -all "/" $CONFIG_OLD "\\" temp
	set CONFIG_OLD $temp
	catch {exec "copy $CONFIG $CONFIG_OLD"}
	exec "copy $TMPCONFIG $CONFIG"
	exec move /Y $TMPCONFIG_H $CONFIG_H
}

puts " "
puts "The configuration is complete!"
puts "\n"
exit
