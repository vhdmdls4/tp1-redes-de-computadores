set terminal pngcairo enhanced font "Times New Roman,10" size 800,600
set output 'part1c_goodput_vs_error.png'

set title 'Goodput Agregado vs. Taxa de Erro do Link (Parte 1c)'
set xlabel 'Taxa de Erro do Link (a nível de byte)'
set ylabel 'Goodput Agregado (bps)'

set grid
set key top right

set logscale x
set format x "1e%L"

plot 'part1c_goodput.dat' using 1:2 title 'Cubic (1 Fluxo)' with linespoints, \
     '' using 1:3 title 'Cubic (2 Fluxos)' with linespoints, \
     '' using 1:4 title 'Cubic (4 Fluxos)' with linespoints, \
     '' using 1:5 title 'NewReno (1 Fluxo)' with linespoints, \
     '' using 1:6 title 'NewReno (2 Fluxos)' with linespoints, \
     '' using 1:7 title 'NewReno (4 Fluxos)' with linespoints
