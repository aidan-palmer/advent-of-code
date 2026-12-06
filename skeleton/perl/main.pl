#!/usr/bin/perl
use warnings;
use strict;




sub main {
    die "Usage: ./main.pl <input.txt>\n" if @ARGV < 1;
    my $filename = $ARGV[0];
    open(FH, '<', $filename) or die $!;
    while (<FH>) {
        print $_;
    }



    close(FH);
}

main();
