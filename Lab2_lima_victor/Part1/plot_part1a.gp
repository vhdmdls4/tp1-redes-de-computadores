set terminal pngcairo enhanced font "Times New Roman,10" size 800,600
set output 'part1a_cwnd_comparison.png'

set title 'Janela de Congestionamento (Cwnd) vs. Tempo'
set xlabel 'Tempo (segundos)'
set ylabel 'Tamanho da Cwnd (bytes)'

set grid
set key top left

plot 'lab2-part1-TcpCubic-flow0.cwnd' using 1:2 title 'TcpCubic' with lines, \
     'lab2-part1-TcpNewReno-flow0.cwnd' using 1:2 title 'TcpNewReno' with linespoints
