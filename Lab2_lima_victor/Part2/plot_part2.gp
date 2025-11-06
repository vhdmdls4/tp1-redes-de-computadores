set terminal pngcairo enhanced font "Times New Roman,10" size 800,600
set output 'part2_goodput_vs_nflows.png'

set title 'Goodput Médio vs. N de Fluxos (Parte 2 - Justiça RTT)'
set xlabel 'Número de Fluxos (nFlows)'
set ylabel 'Goodput Médio (bps)'

set grid
set key top right

set xtics ("2" 2, "4" 4, "6" 6, "8" 8)
set mxtics 2

plot 'part2_goodput.dat' using 1:2 title 'Cubic (dest1 - 0.01ms)' with linespoints, \
     '' using 1:3 title 'Cubic (dest2 - 50ms)' with linespoints, \
     '' using 1:4 title 'NewReno (dest1 - 0.01ms)' with linespoints, \
     '' using 1:5 title 'NewReno (dest2 - 50ms)' with linespoints
