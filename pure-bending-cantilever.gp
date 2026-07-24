set grid
set key above
set terminal 'pdf'

set ylabel 'v'
set xlabel 'Number of Elements'
set output 'pure-bending-cantilever-v.pdf'

plot\
	'pure-bending-cantilever.txt' using 1:2 with lines title 'Exact',\
	'pure-bending-cantilever.txt' using 1:4 every 5 with points pointsize 0.5 pointtype 4 title 'Euler-Bernoulli',\
	'pure-bending-cantilever.txt' using 1:6 every 5 with points pointsize 0.5 pointtype 5 title 'Timoshenko Full',\
	'pure-bending-cantilever.txt' using 1:8 every 5 with points pointsize 0.5 pointtype 3 title 'Timoshenko Reduced'

set ylabel '{/Symbol q}'
set output 'pure-bending-cantilever-t.pdf'

plot\
	'pure-bending-cantilever.txt' using 1:3 with lines title 'Exact',\
	'pure-bending-cantilever.txt' using 1:5 every 5 with points pointsize 0.5 pointtype 4 title 'Euler-Bernoulli',\
	'pure-bending-cantilever.txt' using 1:7 every 5 with points pointsize 0.5 pointtype 5 title 'Timoshenko Full',\
	'pure-bending-cantilever.txt' using 1:9 every 5 with points pointsize 0.5 pointtype 3 title 'Timoshenko Reduced'