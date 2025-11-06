#!/bin/bash

echo "Iniciando execuções da Parte 1c (Goodput vs. Taxa de Erro)..."
echo "Total de 30 simulações."

PROTOS=("TcpCubic" "TcpNewReno")
FLOWS=("1" "2" "4")
ERRORS=("0.00001" "0.00005" "0.0001" "0.0005" "0.001")

for prot in "${PROTOS[@]}"; do
    for flows in "${FLOWS[@]}"; do
        for error in "${ERRORS[@]}"; do
            LOG_FILE="part1c-${prot}-${flows}flows-${error}.log"
            echo "----------------------------------------------------"
            echo "Executando: $prot, $flows Fluxos, Taxa de Erro $error"
            echo "Salvando em: $LOG_FILE"
            echo "----------------------------------------------------"
            
            ./ns3 run "scratch/lab2-part1.cc --dataRate=1Mbps --delay=1ms --errorRate=$error --nFlows=$flows --transport_prot=$prot" |& tee $LOG_FILE
            
            echo "Execução concluída."
        done
    done
done

echo "Todas as 30 execuções da Parte 1c foram concluídas."
