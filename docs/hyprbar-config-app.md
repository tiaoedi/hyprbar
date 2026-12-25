# Central de configurações do Hyprbar

## Escopo

O aplicativo auxiliar `hyprbar-config` está em:

```text
contrib/apps/hyprbar-install-cursor/
```

Ele é independente do núcleo C++ do Hyprbar e reúne:

- opções do Hyprland em execução;
- seletor de efeito de vidro;
- editor Lua avançado;
- temas de ícones;
- temas de cursor;
- catálogos e instalação explícita de fontes externas.

O lançador principal da central é:

```sh
./contrib/apps/hyprbar-install-cursor/run-settings.sh
```

O lançador histórico de cursores continua disponível:

```sh
./contrib/apps/hyprbar-install-cursor/run.sh
```

## Dependências

O app exige:

- Python 3.10 ou mais recente;
- Tkinter;
- Pillow com `ImageTk`;
- `libXcursor.so.1`;
- uma sessão gráfica para a interface Tk;
- Hyprland com configuração Lua para o módulo Hyprland;
- `luac` no `PATH` para validar o Lua antes de salvar;
- librsvg/Cairo ou ImageMagick para prévias SVG.

Os scripts verificam as dependências e não instalam pacotes automaticamente.
No NixOS, eles acrescentam `/run/current-system/sw/lib` a
`LD_LIBRARY_PATH`, pois essa biblioteca pode não aparecer no cache global do
`ldconfig`. No Fedora, as bibliotecas normalmente são descobertas pelo sistema.

Selecione outro interpretador quando necessário:

```sh
PYTHON=/caminho/para/python3 \
  ./contrib/apps/hyprbar-install-cursor/run-settings.sh
```

## Fluxo do módulo Hyprland

### Descoberta da sessão

`hyprland_settings.Runtime`:

1. executa `hyprctl instances -j`;
2. seleciona a instância correspondente a `WAYLAND_DISPLAY` ou
   `HYPRLAND_INSTANCE_SIGNATURE`;
3. lê `/proc/<pid>/cmdline` e `/proc/<pid>/environ`;
4. descobre o arquivo Lua ativo, respeitando `--config`;
5. aguarda brevemente uma substituição atômica do arquivo;
6. rejeita uma configuração ausente com mensagem acionável.

Nenhum comando usa shell intermediário. Comandos `hyprctl` têm timeout e erros
de stderr/stdout são convertidos em exceções exibidas na interface.

### Leitura e edição

O carregamento é somente leitura. Os valores vêm de
`hyprctl descriptions -j` e são normalizados por tipo:

- booleanos;
- inteiros;
- floats;
- strings;
- vetores de cor;
- opções agrupadas por categoria.

O editor avançado mantém o Lua completo em memória. O botão principal é a
única ação de aplicação; editar, selecionar ou filtrar não grava no disco nem
altera o compositor.

### Efeito de vidro

O preset usa três opções:

```text
decoration:blur:enabled
decoration:active_opacity
decoration:inactive_opacity
```

Ativado:

```text
blur = true
active_opacity = 0.9
inactive_opacity = 0.9
```

Desativado:

```text
blur = false
active_opacity = 1.0
inactive_opacity = 1.0
```

O preset exige que as três opções estejam presentes, editáveis e com tipos
compatíveis. O app não apresenta o seletor como disponível quando o compositor
não oferece o schema esperado.

## Segurança da gravação Lua

O salvamento ocorre em uma transação:

1. valida UTF-8;
2. executa `luac -p` em arquivo temporário;
3. verifica se o arquivo não mudou desde a leitura;
4. confirma `misc:disable_autoreload`;
5. cria backup exclusivo com UUID;
6. grava conteúdo temporário no mesmo diretório;
7. faz `fsync`;
8. substitui com `os.replace`;
9. relê o arquivo e compara o conteúdo;
10. recarrega o Hyprland;
11. verifica os valores no runtime;
12. restaura o original quando a substituição ou verificação falha.

O app não executa o Lua para validar a sintaxe. A recarga do Hyprland pode
executar hooks existentes na configuração; por isso o editor avançado exibe
aviso e exige confirmação explícita.

## Efeito de vidro e Home Manager

O Home Manager pode publicar `hyprland.lua` como symlink para o Nix store.
Esse destino é somente leitura e não pode ser editado pelo app. No setup
NixOS deste usuário, o repositório `Meu-Nix` instala o arquivo como regular
durante a ativação e faz a troca de forma atômica.

Em Fedora ou em outro sistema não-Nix, o app funciona diretamente com um
arquivo regular em `~/.config/hypr/hyprland.lua`. Não copie o mecanismo
específico de ativação do NixOS para o Fedora.

## Cursor e ícones

### Cursores

O gerenciador:

- descobre temas em diretórios de usuário e sistema;
- limita leitura e tamanhos;
- aceita Xcursor e Hyprcursor;
- carrega prévias Xcursor com `libXcursor`;
- instala em diretório temporário;
- rejeita links que escapem do pacote;
- preserva temas já instalados;
- só aplica depois de confirmação.

### Ícones

O gerenciador:

- valida `index.theme`;
- limita arquivos, bytes e profundidade operacional;
- recusa travessia de diretórios;
- audita links simbólicos;
- usa instalação temporária e publicação atômica;
- cria backups antes de aplicar;
- não aplica um tema automaticamente após instalação.

## Prévia SVG

Antes de rasterizar, o app valida o XML e recusa:

- `DOCTYPE` e entidades;
- `<script>`;
- `<foreignObject>`;
- `@import`;
- referências externas em `href`;
- referências externas em `url(...)`.

Quando librsvg/Cairo estão disponíveis, usa a API nativa via `ctypes`. Quando
não estão, usa `convert` do ImageMagick por stdin/stdout, sem abrir nome de
arquivo controlado pelo usuário e com timeout de 10 segundos. Se nenhum backend
estiver disponível, a interface informa que PNG continua disponível.

## Rede e downloads

Catálogos externos só são consultados por ação explícita. Downloads validam
origem, redirecionamentos, tamanho, digest e formato antes da instalação.
Arquivos temporários são removidos também em falhas.

## Testes

Execute na raiz deste diretório:

```sh
cd contrib/apps/hyprbar-install-cursor
python3 -m compileall -q *.py
python3 -m unittest discover -v
```

No NixOS, se necessário:

```sh
LD_LIBRARY_PATH="/run/current-system/sw/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
  python3 -m unittest discover -v
```

O conjunto funcional validado após as correções inclui 93 testes direcionados
para Hyprland, aplicação, cursores, ícones e downloads. Os testes de layout Tk
podem depender da escala configurada pelo display; nesta sessão, a escala Tk
1.333 produz uma janela física maior que o valor lógico solicitado, sem
indicar falha de operação ou gravação.

## Histórico da correção

- `c3a23c09`: launchers NixOS, fallback SVG e tolerância à troca transitória
  da configuração;
- `47b630c`: troca atômica do arquivo no módulo Home Manager, no repositório
  `Meu-Nix`.
