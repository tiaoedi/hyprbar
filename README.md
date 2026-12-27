# Hyprbar

![Ícone do Hyprbar](assets/hyprbar.svg)

Shell de desktop nativo para Wayland, com barra, widgets, dock, launcher, notificações, controles de sessão e seletor de papéis de parede. O Hyprbar é mantido por `tiaoedi`.

- Desenvolvedor: `sebastao .o santana` (GitHub: [@tiaoedi](https://github.com/tiaoedi))
- YouTube: [Linux Livre](https://www.youtube.com/@linuxlivre9008)

## Baixar e instalar

As releases publicadas no GitHub incluem o tarball do código-fonte, o RPM para Fedora 44 x86_64 e os checksums SHA-256; consulte [Releases](https://github.com/tiaoedi/hyprbar/releases). Para verificar o download, confira o `SHA256SUMS` (e, para o RPM, o arquivo `.rpm.sha256`) da mesma versão antes de instalar. Para compilar no Fedora, siga [`INSTALACAO-PT-BR.md`](INSTALACAO-PT-BR.md) e [`BUILDING.md`](BUILDING.md).

Para iniciar automaticamente no Hyprland, adicione `exec-once = hyprbar --daemon` à configuração do compositor. No Niri, consulte [`docs/user/compositor-settings/niri.mdx`](docs/user/compositor-settings/niri.mdx). A documentação complementar está em [`docs/user/getting-started/installation.mdx`](docs/user/getting-started/installation.mdx).

## Instalação em outro PC: Hyprbar e aplicativos auxiliares

Siga o [guia completo em português](INSTALACAO-PT-BR.md) para instalar o Hyprbar, os plugins próprios, a central de configurações, os gerenciadores de ícones/cursores, o tema `hyprbar-1`, os ícones, a fonte e a extensão **Hyprbar · Nova aba**. Também estão documentadas as integrações opcionais de cores para Chrome/Brave e GTK4. O guia separa dependências, instalação, abertura e aplicação de configurações, e informa quais adaptações locais ainda exigem backup separado. Baixar o repositório não restaura automaticamente todo o desktop nem instala todos os auxiliares.

## Compatibilidade verificada

| Ambiente                          | Verificação deste fork                                                               |
| --------------------------------- | ------------------------------------------------------------------------------------ |
| Fedora 44 x86_64                  | Compilação do código-fonte e suíte de testes verificados; RPM publicado nas releases |
| Hyprland 0.56.2                   | Execução verificada na base 5.2.1; revalidação na 5.8.0.2 pendente                   |
| Niri                              | Configuração de inicialização validada; execução não verificada                      |
| Outros compositores/distribuições | Não verificados                                                                      |

É necessário iniciar em uma sessão Wayland com suporte EGL/GLES. Áudio depende de PipeWire/WirePlumber; recursos opcionais podem depender de serviços disponíveis na sessão. A compatibilidade efetiva varia conforme os protocolos e recursos oferecidos pelo compositor.

## Integrações externas

O Hyprbar usa integrações externas para alguns recursos opcionais, como catálogos de paletas e templates, localização, consulta de IP público e OAuth do Google Calendar. A telemetria é opt-in (`telemetry_enabled = false` por padrão). Os serviços externos, seus operadores e o tratamento dos dados não são verificados por este repositório; consulte [`NETWORK-PRIVACY.md`](NETWORK-PRIVACY.md) para os endpoints e detalhes técnicos. Nenhuma política externa é apresentada como política do Hyprbar. `offline_mode = true` bloqueia novos pedidos pelo cliente HTTP compartilhado do Hyprbar, mas não cancela transferências já em andamento e não é firewall: navegador, outros processos e caminhos arbitrários de plugins podem continuar usando a rede. Caches locais ainda podem ser lidos. Veja `NETWORK-PRIVACY.md` e a documentação de [localização](docs/user/services/location.mdx), [calendário](docs/user/services/calendar.mdx) e [configuração](docs/user/configuration/shell.mdx).

## Instalação completa (Hyprbar + plugins próprios)

Depois de instalar as dependências indicadas em [`BUILDING.md`](BUILDING.md), na raiz do repositório execute:

```sh
./tools/install-with-community-plugins.sh
```

O script compila e instala o Hyprbar e copia os plugins próprios `calculator` e `wellbeing` para o diretório do usuário. Ele não sobrescreve plugins já existentes, não ativa atalhos/configurações e não instala os catálogos externos; consulte **Configurações → Plugins** para ativar plugins e gerenciar as fontes oficial/community.

## Central de configurações (aplicativo auxiliar)

A nova **Central de configurações do Hyprland** reúne opções da versão em execução, seletor **Efeito de vidro (blur)**, editor Lua avançado com diff/backups, temas de ícones e o **hyprbar-install cursor**. Cursores têm prévias reais, tamanhos disponíveis, instalação local e nove fontes GitHub; ícones têm três fontes GitHub e aplicação separada, além de seis temas GNOME-Look catalogados com estado de segurança explícito — somente NeoLine habilitado para instalação verificada. Ambos aceitam repositório GitHub personalizado. Catálogos externos abrem somente por clique. A interface acompanha a paleta claro/escuro do Hyprbar, sem modificar a barra.

Para baixar e abrir a central, inclusive depois de formatar (com as dependências instaladas):

```sh
git clone --branch main https://github.com/tiaoedi/hyprbar.git
cd hyprbar
./contrib/apps/hyprbar-install-cursor/run-settings.sh
# Entrada original de cursores:
./contrib/apps/hyprbar-install-cursor/run.sh
```

O clone preserva o programa, não seus temas baixados nem configurações pessoais. Antes de formatar, faça um backup separado desses arquivos. Os comandos acima não instalam dependências nem criam atalhos no menu.

É um aplicativo Python/Tkinter independente do núcleo, não instalado pelo instalador principal. Consulte [dependências, instalação segura e limites da troca em aplicativos abertos](contrib/apps/hyprbar-install-cursor/README.md). A aplicação sincroniza as configurações de cursor; alguns aplicativos precisam ser reabertos, sempre com confirmação.

O funcionamento detalhado da central, incluindo a transação de gravação Lua, o seletor de vidro, a segurança dos downloads, o fallback de prévias SVG e a diferença entre NixOS e Fedora está em [`docs/hyprbar-config-app.md`](docs/hyprbar-config-app.md).

## Instalar o cursor hyprbar-1 em outro PC

O tema `hyprbar-1` está incluído neste repositório, com Xcursor e Hyprcursor, fontes SVG, licença e prévia. Para instalar em outro PC Linux ou depois de formatar:

```sh
git clone --branch main https://github.com/tiaoedi/hyprbar.git
cd hyprbar
mkdir -p "$HOME/.local/share/icons"
if [ -e "$HOME/.local/share/icons/hyprbar-1" ] || [ -L "$HOME/.local/share/icons/hyprbar-1" ]; then
    printf '%s\n' 'hyprbar-1 já existe; nenhuma cópia foi realizada.'
else
    cp -aT --no-clobber tools/hyprbar-cursors/hyprbar-1 "$HOME/.local/share/icons/hyprbar-1"
fi
```

Se já tiver clonado o repositório, use a pasta existente em vez de repetir `git clone` e `cd hyprbar`.

Depois, selecione **hyprbar-1** nas configurações de cursor do desktop ou na central acima. Escolha **28 px** para usar o tamanho recomendado aqui; o tema também oferece 24, 32, 40, 48 e 64 px. Copiar instala apenas o tema: não o ativa, não compila o Hyprbar e não transfere configurações pessoais. Alguns aplicativos abertos podem precisar ser reabertos para atualizar o cursor. Não use `sudo`.

Os arquivos ficam em [`tools/hyprbar-cursors/hyprbar-1/`](tools/hyprbar-cursors/hyprbar-1/), e os detalhes em [`tools/hyprbar-cursors/README.md`](tools/hyprbar-cursors/README.md).

## Compilar do código-fonte

Consulte [`BUILDING.md`](BUILDING.md) para dependências e instruções por distribuição. Exemplo:

```sh
git clone --depth 1 https://github.com/tiaoedi/hyprbar.git
cd hyprbar
just configure release
just build release
sudo just install release
```

Para migrar uma configuração existente, consulte a ajuda do importador de compatibilidade antes de aplicar qualquer cópia. Alguns identificadores históricos de configuração, plugins e integrações são mantidos para compatibilidade; a identidade, os caminhos novos e o desenvolvimento do projeto são próprios do Hyprbar.

## Sobre o Hyprbar

Abra **Configurações → Sobre** para ver a versão instalada, o desenvolvedor e os links do GitHub e do canal Linux Livre. Também é possível abrir a seção com `hyprbar msg settings-open about`.

O logo fornecido pelo mantenedor (`capa-canal.jpg`) está incorporado em `assets/hyprbar.svg`, sem depender de um caminho pessoal. O mesmo asset é usado pelo ícone do aplicativo, pela seção Sobre e pelo logo padrão da Central de Controle; um `custom_image` configurado continua tendo prioridade.

## Apoiar o projeto

O Hyprbar é mantido de forma independente por `tiaoedi`. Se o projeto é útil para você e quiser apoiar o desenvolvimento, entre em contato pelo e-mail **<tiaoedi@outlook.com>** para combinar a doação.

## Créditos e licença

O histórico do código-fonte e os créditos de origem estão em [`CREDITS.md`](CREDITS.md); o processo para acompanhar novas versões do upstream está em [`UPSTREAM.md`](UPSTREAM.md). A licença principal é MIT; componentes incluídos em `third_party/` e a fonte Tabler mantêm suas próprias licenças. Consulte [`LICENSE`](LICENSE) e os avisos de cada componente antes de redistribuir.
