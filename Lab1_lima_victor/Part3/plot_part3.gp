set terminal pngcairo enhanced font "Times New Roman,10" size 800,600
set output 'delay_wifi_vs_pacote.png'

set title 'Atraso End-to-End (Topologia WiFi) vs. N do Pacote'
set xlabel 'N do Pacote'
set ylabel 'Atraso End-to-End (ms)'

set grid
set key top right
set yrange [0:*]
set xtics 1

plot 'atrasos_wifi.dat' using 1:2 title 'Topologia WiFi (Parte 3)' with linespoints