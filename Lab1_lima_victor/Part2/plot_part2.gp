set terminal pngcairo enhanced font "Times New Roman,10" size 800,600
set output 'delay_vs_packet.png'

set title 'Atraso End-to-End vs. N de Pacotes'
set xlabel 'N de Pacotes'
set ylabel 'Atraso End-to-End (ms)'

set grid
set key top right
set yrange [0:*]

set xtics 1

plot 'atrasos.dat' using 1:2 title 'Topologia Original' with linespoints, \
     ''           using 1:3 title 'Topologia Modificada' with linespoints
