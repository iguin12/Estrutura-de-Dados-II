# Sistema de Gerenciamento de Senhas de Atendimento Clínico

Trabalho da disciplina **Estrutura de Dados II** (UDF), feito em linguagem C.

## Objetivo
Organizar a triagem e as filas de atendimento de uma clínica: o sistema cadastra os pacientes, classifica cada um por prioridade, emite senhas sequenciais e controla a ordem de chamada.

## Funcionalidades
- **Registro de senhas:** o atendente informa gênero, idade, gestante e lactante (só para F), necessidade especial e obesidade.
- **Classificação automática:**
  | Código | Categoria | Condição |
  |---|---|---|
  | U | Urgente | idade > 80 anos |
  | P | Preferencial | gestante, lactante, PcD, obesidade, mulher ≥ 60, homem ≥ 65 |
  | N | Normal | nenhuma condição de prioridade |
- **Numeração independente** por categoria: U001, U002… P001… N001…
- **Atendimento:** consultar a próxima senha, chamar o paciente, ver a senha em atendimento e finalizar o atendimento.
- **Painel de chamada:** mostra a senha atual, a categoria, as próximas senhas e a quantidade em espera por categoria.

## Regras de funcionamento
- Ordem de chamada: **Urgente > Preferencial > Normal**.
- **FIFO** dentro de cada categoria (uma fila circular para cada uma).
- A senha chamada sai da fila, então nunca volta para ela.
- Só um atendimento por vez: é preciso finalizar o atual antes de chamar o próximo.
- As entradas são validadas: opção do menu, gênero M/F, idade de 0 a 130 e respostas S/N.

> As faixas etárias são regras didáticas da atividade e não substituem uma avaliação clínica.

## Estruturas de dados
- `Paciente`: dados do paciente, senha e categoria.
- `Fila`: fila circular em vetor (`inicio`, `fim`, `tamanho`), com capacidade `MAX_FILA`.
- `Sistema`: as 3 filas, os contadores de senha, o paciente em atendimento e o total de atendidos.

## Funções implementadas
| Função | Responsabilidade |
|---|---|
| `ler_linha`, `ler_inteiro`, `ler_sim_nao`, `ler_genero` | Leitura e validação da entrada |
| `fila_inicializar`, `fila_vazia`, `fila_cheia`, `fila_inserir`, `fila_remover` | Operações da fila FIFO |
| `sistema_inicializar` | Estado inicial do sistema |
| `cadastrar_paciente` | Coleta dos dados do paciente |
| `classificar_paciente` | Define a categoria (U/P/N) |
| `gerar_senha` | Gera a senha sequencial da categoria |
| `registrar_senha` | Cadastro, classificação, geração e inclusão na fila |
| `proxima_categoria`, `consultar_proxima` | Descobre a próxima senha a ser chamada |
| `chamar_paciente` | Retira a senha da fila e coloca em atendimento |
| `mostrar_em_atendimento` | Mostra a senha em atendimento |
| `finalizar_atendimento` | Encerra o atendimento e atualiza a fila |
| `exibir_painel` | Painel textual de chamada |
| `exibir_menu`, `executar_opcao` | Menu interativo |

## Compilação e execução
```bash
gcc -Wall -Wextra -std=c99 -o senhas senhas.c
./senhas          # Linux/macOS
senhas.exe        # Windows
```

## Exemplo de uso
Pacientes cadastrados nesta ordem: homem de 30 anos, mulher de 62, homem de 85 e homem de 40 com necessidade especial.
```
>>> Senha emitida: N001 (Normal)
>>> Senha emitida: P001 (Preferencial)
>>> Senha emitida: U001 (Urgente)
>>> Senha emitida: P002 (Preferencial)

==================== PAINEL DE CHAMADA ====================
 Senha atual : ----
 Categoria   : ----
-----------------------------------------------------------
 Proximas senhas (ordem de chamada):
  U001 P001 P002 N001
-----------------------------------------------------------
 Em espera -> Urgente: 1 | Preferencial: 2 | Normal: 1
 Total atendidos: 0
===========================================================

*** CHAMANDO SENHA U001 - Urgente ***
[AVISO] A senha U001 ainda esta em atendimento. Finalize-a antes de chamar outra.
Atendimento da senha U001 finalizado.
Proxima senha: P001 (Preferencial)
*** CHAMANDO SENHA P001 - Preferencial ***
```

Exemplo de validação:
```
Genero (M/F): x
  Genero invalido. Digite M ou F.
Idade (0 a 130): -5
  Valor invalido. Informe um numero inteiro entre 0 e 130.
```

## Autor
Igor Carvalho de Oliveira, Ciência da Computação, UDF
