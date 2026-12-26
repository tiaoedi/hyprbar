# Sincronização com o upstream

O Hyprbar é um fork independente do Noctalia: a `main` é um snapshot sem ancestral comum com o histórico do upstream, então **não há merge** entre as duas — a sincronização é feita por comparação de árvores e cherry-pick/transplante arquivo a arquivo.

## Fonte pinada

| Item             | Valor                                                                                                                                  |
| ---------------- | -------------------------------------------------------------------------------------------------------------------------------------- |
| Projeto          | [noctalia-dev/noctalia](https://github.com/noctalia-dev/noctalia)                                                                      |
| Versão base      | `v5.8.0`                                                                                                                               |
| Commit           | [`102ad37c506cfa11607b041bb1f32e9c1cac1b36`](https://github.com/noctalia-dev/noctalia/commit/102ad37c506cfa11607b041bb1f32e9c1cac1b36) |
| Rebrand aplicado | commit `b02271f5` (`feat: rebrand Noctalia fork as Hyprbar (reapplied on 5.8.0)`) na branch `sync/noctalia-5.8.0`                      |

Créditos e proveniência completos estão em [`CREDITS.md`](CREDITS.md).

## Branches e seus papéis

| Branch                                  | Papel                                                                                                                                                                         |
| --------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `main`                                  | Linha de desenvolvimento do Hyprbar (snapshot órfão + commits próprios). Única branch de release.                                                                             |
| `sync/noctalia-5.8.0`                   | **Referência canônica do upstream 5.8.0**: histórico completo do upstream até a tag `v5.8.0` + rebrand e port das adições Hyprbar. Ponto de partida da próxima sincronização. |
| `sync/noctalia-5.7.0`                   | Referência histórica do upstream **5.7.0** (ciclo anterior), mantida para auditoria.                                                                                          |
| `origin/fedora-working-state`           | Referência histórica do upstream **5.2.1** (até o commit `bc50dfe`), mantida para auditoria do ciclo anterior.                                                                |
| `origin/main-history-backup-2026-10-12` | Arquivo histórico da primeira tentativa de snapshot limpo (12/10/2026). Não usar em trabalho novo; mantida apenas como registro.                                              |

A antiga `hyprbar-v5.2.1` apontava para o mesmo commit de `fedora-working-state` e foi apagada por duplicação.

Comparação útil entre as árvores (funciona mesmo sem ancestral comum):

```sh
git diff --stat sync/noctalia-5.8.0 main
```

## Esquema de versão próprio

`VERSION` = versão do upstream + revisão do Hyprbar: `<upstream>.N` (exemplo: `5.8.0.1` = upstream `5.8.0`, revisão Hyprbar 1). Assim `hyprbar --version` se distingue do upstream puro de mesmo número.

Ao bumpar, três coisas juntas:

1. `VERSION` e `Version:` em `packaging/rpm/hyprbar.spec` (o CI falha se divergirem);
2. tag `v<VERSION>` (o workflow de release valida tag ↔ `VERSION`);
3. **não** tocar nas strings de proveniência (`baseado no Noctalia v5.8.0`) em README/CREDITS/traduções) — elas descrevem a origem do código e são verificadas pelos testes de branding/identidade. Só mudam numa ressincronização para outra versão do upstream.

## Checklist de ressincronização para uma nova versão do upstream

1. Busque a nova versão/commit no repositório do upstream e anote o hash.
2. A partir da branch de referência do ciclo anterior (`sync/noctalia-5.8.0`), crie a nova branch de referência na tag do upstream e reaplique, via cherry-pick, o rebrand e o port das adições Hyprbar do ciclo anterior, resolvendo conflitos arquivo a arquivo.
3. Transplante as adições só-Hyprbar da `main`: `contrib/` (plugins, central de configurações), `tools/hyprbar-cursors/`, `tools/hyprbar-icons/`, temas/paleta/fontes em `assets/`, guias PT-BR e os arquivos de identidade (`src/` rebrand, `tests/hyprbar_*`). Use o `git diff --stat` acima como mapa.
4. Atualize as strings de proveniência para a nova versão do upstream (README, CREDITS, `INSTALACAO-PT-BR.md`, traduções `settings.about.provenance`) e o commit pinado neste arquivo/`CREDITS.md`.
5. Bumpe `VERSION`/`spec` no esquema `<upstream>.1` e revise `PACKAGING.md` (status de compatibilidade verificada).
6. Verifique localmente: `just format-check`, `just test debug`, `just lint`, `just test-contrib` e `just test-plugins` verdes.
7. Dry-run do release (**Actions → Release → Run workflow** com *dry_run* marcado) conferindo tarball, RPM Fedora 44 e `SHA256SUMS`.
8. Smoke test numa sessão real (Fedora + Hyprland) antes de publicar a tag.
