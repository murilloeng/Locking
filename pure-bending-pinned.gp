set grid
set key above
set terminal 'pdf'

set ylabel '{/Symbol q}_1'
set xlabel 'Number of Elements'
set output 'pure-bending-pinned-v.pdf'

plot\
	'pure-bending-pinned.txt' using 1:2 with lines title 'Exact',\
	'pure-bending-pinned.txt' using 1:4 every 5 with points pointsize 0.5 pointtype 4 title 'Euler-Bernoulli',\
	'pure-bending-pinned.txt' using 1:6 every 5 with points pointsize 0.5 pointtype 5 title 'Timoshenko Full',\
	'pure-bending-pinned.txt' using 1:8 every 5 with points pointsize 0.5 pointtype 3 title 'Timoshenko Reduced'

set ylabel '{/Symbol q}_2'
set output 'pure-bending-pinned-t.pdf'

plot\
	'pure-bending-pinned.txt' using 1:3 with lines title 'Exact',\
	'pure-bending-pinned.txt' using 1:5 every 5 with points pointsize 0.5 pointtype 4 title 'Euler-Bernoulli',\
	'pure-bending-pinned.txt' using 1:7 every 5 with points pointsize 0.5 pointtype 5 title 'Timoshenko Full',\
	'pure-bending-pinned.txt' using 1:9 every 5 with points pointsize 0.5 pointtype 3 title 'Timoshenko Reduced'