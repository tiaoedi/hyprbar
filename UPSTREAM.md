# Sincronização com o upstream

O Hyprbar é um fork independente do Noctalia: a `main` é um snapshot sem ancestral comum
com o histórico do upstream, então **não há merge** entre as duas — a
sincronização é feita por comparação de árvores e cherry-pick/transplante
arquivo a arquivo.

## Fonte pinada

| Item | Valor |
|---|---|
| Projeto | [noctalia-dev/noctalia](https://github.com/noctalia-dev/noctalia) |
| Versão base | `v5.2.1` |
| Commit | [`6ef43e2bf2f3d5b4205ec72a72e34a2ab76ce3b4`](https://github.com/noctalia-dev/noctalia/commit/6ef43e2bf2f3d5b4205ec72a72e34a2ab76ce3b4) |
| Rebrand aplicado | commit `bc50dfe` (`feat: rebrand Noctalia fork as Hyprbar`) na branch de referência |

Créditos e proveniência completos estão em [`CREDITS.md`](CREDITS.md).

## Branches e seus papéis

| Branch | Papel |
|---|---|
| `main` | Linha de desenvolvimento do Hyprbar (snapshot órfão + commits próprios). Única branch de release. |
| `origin/fedora-working-state` | **Referência canônica do upstream**: histórico completo do upstream até o commit pinado + commit de rebrand. Ponto de partida de uma sincronização. |
| `origin/main-history-backup-2026-10-12` | Arquivo histórico da primeira tentativa de snapshot limpo (12/10/2026). Não usar em trabalho novo; mantida apenas como registro. |

A antiga `hyprbar-v5.2.1` apontava para o mesmo commit de
`fedora-working-state` e foi apagada por duplicação.

Comparação útil entre as árvores (funciona mesmo sem ancestral comum):

```sh
git diff --stat origin/fedora-working-state main
```

## Esquema de versão próprio

`VERSION` = versão do upstream + revisão do Hyprbar: `<upstream>.N`
(exemplo: `5.2.1.1` = upstream `5.2.1`, revisão Hyprbar 1). Assim
`hyprbar --version` se distingue do upstream puro de mesmo número.

Ao bumpar, três coisas juntas:

1. `VERSION` e `Version:` em `packaging/rpm/hyprbar.spec` (o CI falha se divergirem);
2. tag `v<VERSION>` (o workflow de release valida tag ↔ `VERSION`);
3. **não** tocar nas strings de proveniência (`baseado no Noctalia v5.2.1`) em
   README/CREDITS/traduções) — elas descrevem a origem do código e são
   verificadas pelos testes de branding/identidade. Só mudam numa
   ressincronização para outra versão do upstream.

## Checklist de ressincronização para uma nova versão do upstream

1. Busque a nova versão/commit no repositório do upstream e anote o hash.
2. A partir de `origin/fedora-working-state`, avance a referência até o novo
   commit (merge ou cherry-picks do upstream, que tem histórico completo) e
   reaplique o rebrand (`bc50dfe`), resolvendo conflitos arquivo a arquivo.
3. Transplante as adições só-Hyprbar da `main`: `contrib/` (plugins, central
   de configurações), `tools/hyprbar-cursors/`, `tools/hyprbar-icons/`,
   temas/paleta/fontes em `assets/`, guias PT-BR e os arquivos de identidade
   (`src/` rebrand, `tests/hyprbar_*`). Use o `git diff --stat` acima como mapa.
4. Atualize as strings de proveniência para a nova versão do upstream
   (README, CREDITS, `INSTALACAO-PT-BR.md`, traduções `settings.about.provenance`)
   e o commit pinado neste arquivo/`CREDITS.md`.
5. Bumpe `VERSION`/`spec` no esquema `<upstream>.1` e revise
   `PACKAGING.md` (status de compatibilidade verificada).
6. Verifique localmente: `just format-check`, `just test debug`,
   `just lint`, `just test-contrib` e `just test-plugins` verdes.
7. Dry-run do release (**Actions → Release → Run workflow** com
   *dry_run* marcado) conferindo tarball, RPM Fedora 44 e `SHA256SUMS`.
8. Smoke test numa sessão real (Fedora + Hyprland) antes de publicar a tag.
