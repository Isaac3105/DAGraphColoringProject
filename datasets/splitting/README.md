# Description of datasets for the splitting algorithm

Estes casos complementam `datasets/basic`: aqui o algoritmo **basic** falha (ou a instância é impossível), e o **splitting** é necessário — ou também falha.

| Range         | Registers        | Basic (2 reg) | Splitting (2 reg) | Allocation        |
| ------------- | ---------------- | ------------- | ----------------- | ----------------- |
| `ranges1.txt` | `registers2.txt` | falha         | sucesso           | `allocation1.txt` |
| `ranges2.txt` | `registers2.txt` | falha         | sucesso           | `allocation2.txt` |
| `ranges3.txt` | `registers2.txt` | falha         | falha (não termina) | `allocation3.txt` |
| `ranges4.txt` | `registers2.txt` | falha         | falha (não termina) | `allocation4.txt` |
| `ranges5.txt` | `registers2.txt` | falha         | falha (não termina) | `allocation5.txt` |

Use `registers1.txt` (`algorithm: basic`) para reproduzir apenas a falha do basic nos casos 1–5.

Use `registers3.txt` (`registers: 3`, `algorithm: splitting`) com `ranges1.txt` para uma alocação sem necessidade de split (referência).

## Output

A pasta `output` contém soluções de referência no formato do `Outputter` (webs + atribuição `rN: webM`).

Nos ficheiros `allocation3.txt`–`allocation5.txt`, a linha `error: cannot allocate` indica que o `Runner::run()` devolve erro no **basic**, ou que o **splitting** não consegue concluir a alocação.

Como em `datasets/basic`:

- Os nomes/índices das webs no output podem diferir ligeiramente da vossa implementação após splits.
- Os registos concretos atribuídos podem variar, desde que a coloração seja válida.
