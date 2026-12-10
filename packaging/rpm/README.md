# Fedora RPM

A partir da v5.2.1, há RPM pré-compilado e checksums SHA-256 publicados na [página de Releases](https://github.com/tiaoedi/hyprbar/releases). O spec destina-se ao Fedora 44 x86_64; não há repositório DNF configurado — baixe o arquivo da release e instale com `dnf install` local.

## Verificação e instalação

Baixe o RPM e os arquivos SHA-256 da mesma versão na página de Releases e verifique assim (substitua `<versão>` pela versão da release baixada, por exemplo `5.2.1.1`):

```sh
sha256sum -c hyprbar-<versão>-1.fc44.x86_64.rpm.sha256
sudo dnf install ./hyprbar-<versão>-1.fc44.x86_64.rpm
```

Releases não são assinadas por GPG nesta etapa; um SHA-256 pode detectar corrupção acidental, não comprova autoria. O pacote não é instalado no host durante a compilação.

## Reproduzir a compilação

A partir da raiz do repositório, crie o arquivo de origem e expanda o spec antes do build:

```sh
version=$(tr -d '\n' < VERSION)
mkdir -p "$HOME/rpmbuild/SOURCES"
git archive --format=tar.gz --prefix="hyprbar-${version}/" HEAD \
  -o "$HOME/rpmbuild/SOURCES/hyprbar-${version}.tar.gz"
rpmspec -P packaging/rpm/hyprbar.spec
RPM_BUILD_NCPUS=4 rpmbuild -ba packaging/rpm/hyprbar.spec
```

O spec usa as macros Meson do Fedora, executa os testes com diretórios HOME/XDG isolados, inclui assets e licenças de dependências vendorizadas e gera completions Bash/Zsh/Fish do executável recém-compilado. Requisitos de bibliotecas compartilhadas são gerados pelo RPM a partir dos binários.

O workflow de release compila o RPM num contêiner Fedora 44 e instala o pacote gerado nesse ambiente como smoke test antes de publicar.

Fedora 44 x86_64 é o único alvo de pacote planejado para esta primeira versão. As dependências listadas para outras distribuições em `BUILDING.md` não foram validadas para o Hyprbar.
