#!/bin/bash
echo "Iniciando execuções da Parte 2 (Goodput vs. nFlows)..."
echo "Total de 80 simulações (2 prot. * 4 nFlows * 10 execuções)."

PROTOCOLS=("TcpCubic" "TcpNewReno")
NFLOWS_LIST=(2 4 6 8)
RUNS=10

DATA_RATE="1Mbps"
DELAY="20ms"
ERROR_RATE="0.00001"

COUNT=1

for PROT in "${PROTOCOLS[@]}"; do
    for N in "${NFLOWS_LIST[@]}"; do
        echo "----------------------------------------------------"
        echo "Iniciando 10 execuções para: $PROT, $N Fluxos"
        echo "----------------------------------------------------"
        for (( R=0; R<$RUNS; R++ )); do
            LOG_FILE="part2-log-${PROT}-${N}flows-run${R}.log"
            echo "Execução $COUNT/80: $PROT, $N Fluxos, Run $R... Salvando em: $LOG_FILE"
            
            ./ns3 run "scratch/lab2-part2.cc --dataRate=$DATA_RATE --delay=$DELAY --errorRate=$ERROR_RATE --nFlows=$N --transport_prot=$PROT --run=$R" |& tee $LOG_FILE
            
            echo "Execução $R concluída."
            COUNT=$((COUNT+1))
        done
    done
done

echo "Todas as 80 execuções da Parte 2 foram concluídas."
