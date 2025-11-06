set terminal pngcairo enhanced font "Times New Roman,10" size 800,600
set output 'part1b_goodput_vs_delay.png'

set title 'Goodput Agregado vs. Atraso do Link (Parte 1b)'
set xlabel 'Atraso do Link de Gargalo (ms)'
set ylabel 'Goodput Agregado (bps)'

set grid
set key top right
set yrange [0:*]

set xtics ("50" 50, "100" 100, "150" 150, "200" 200, "250" 250, "300" 300)

plot 'part1b_goodput.dat' using 1:2 title 'Cubic (1 Fluxo)' with linespoints, \
     '' using 1:3 title 'Cubic (2 Fluxos)' with linespoints, \
     '' using 1:4 title 'Cubic (4 Fluxos)' with linespoints, \
     '' using 1:5 title 'NewReno (1 Fluxo)' with linespoints, \
     '' using 1:6 title 'NewReno (2 Fluxos)' with linespoints, \
     '' using 1:7 title 'NewReno (4 Fluxos)' with linespoints

