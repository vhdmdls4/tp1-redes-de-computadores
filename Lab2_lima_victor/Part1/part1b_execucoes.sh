#!/bin/bash
echo "Iniciando execuções da Parte 1b (Goodput vs. Atraso)..."
echo "Total de 36 simulações."

DATA_RATE="1Mbps"
ERROR_RATE="0.00001"
PROTOCOLS=("TcpCubic" "TcpNewReno")
N_FLOWS=(1 2 4)
DELAYS=("50ms" "100ms" "150ms" "200ms" "250ms" "300ms")

# --- Loop de Execução ---
for proto in "${PROTOCOLS[@]}"; do
    for flows in "${N_FLOWS[@]}"; do
        for delay in "${DELAYS[@]}"; do
            
            LOG_FILE="part1b-${proto}-${flows}flows-${delay}.log"
            echo "----------------------------------------------------"
            echo "Executando: ${proto}, ${flows} Fluxos, Atraso ${delay}"
            echo "Salvando em: ${LOG_FILE}"
            echo "----------------------------------------------------"
            
            COMMAND="./ns3 run \"scratch/lab2-part1.cc --dataRate=${DATA_RATE} --delay=${delay} --errorRate=${ERROR_RATE} --nFlows=${flows} --transport_prot=${proto}\" |& tee ${LOG_FILE}"
            eval $COMMAND
            
            echo "Execução concluída."
            sleep 1
        done
    done
done

echo "Todas as 36 execuções da Parte 1b foram concluídas."
