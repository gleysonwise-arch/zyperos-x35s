# ZyperOS no Powkiddy X35S

Port **experimental** do [ZyperOS](https://github.com/tarikbc/ZyperOS) para o **Powkiddy X35S** (Rockchip RK3566).

Este repositório não guarda uma cópia do ZyperOS. Ele guarda só o que é do X35S e, a cada build, baixa a **última versão estável do ZyperOS**, coloca o port por cima, compila e publica:

- a imagem do cartão (`ZyperOS-v<versão>-x35s.img.xz`), para gravar no microSD;
- os arquivos que o **próprio aparelho** baixa em *MENU > System Update*.

Um GitHub Actions confere todo dia se saiu versão nova do ZyperOS e, se saiu, gera a versão do X35S sozinho.

> **Estado: nunca foi ligado num X35S de verdade.** Não é um projeto oficial do ZyperOS. Tudo aqui foi escrito a partir de árvores de dispositivo (kernel mainline, ROCKNIX e dArkOS), sem medir nada num aparelho. A primeira imagem pode não dar boot. Leia "O que foi conferido e o que não foi".

## Por que não é igual à adaptação do dArkOS

A adaptação do dArkOS pega uma imagem pronta de outro aparelho com o mesmo chip (RK2023, RK3566) e troca kernel, device tree e U-Boot. O ZyperOS não tem imagem nenhuma para RK3566: ele só existe para RK3326 e Allwinner, e é um sistema próprio (Buildroot, launcher e emulação feitos para cada aparelho). Então aqui o X35S entra como **um aparelho novo dentro do código do ZyperOS**, compilado do código-fonte.

## Nome e marca: leia antes de publicar

O código do ZyperOS é GPL-3.0 e pode ser modificado à vontade. Mas a política de marca do autor ([TRADEMARK.md](https://github.com/tarikbc/ZyperOS/blob/main/TRADEMARK.md)) pede que um build **modificado e distribuído** não use o nome "ZyperOS" nem o mascote Zyper, e este port mantém os dois dentro do sistema.

- **Uso seu, no seu aparelho**: sem problema. O workflow sempre deixa os arquivos como *artifact* do build (Actions > o build > Artifacts), que só você baixa.
- **Publicar em Releases** (é o que a atualização pelo aparelho precisa, porque o X35S baixa de lá): é distribuição. Antes, peça ao autor. Ele diz na política que a resposta a um pedido razoável costuma ser sim, e o caminho natural é abrir uma issue "New device" no ZyperOS oferecendo o port (o ideal é ele entrar no projeto oficial). Com a permissão, crie no repositório a variável `PUBLISH_RELEASES` com valor `true` (Settings > Secrets and variables > Actions > Variables) e os builds passam a publicar.

O build já faz o resto do que a política pede: a atualização aponta para este repositório (nunca para o do autor) e o `NOTICE` ganha a linha dizendo que a cópia foi modificada.

## Como colocar para funcionar (uma vez)

1. Crie um repositório **público** no GitHub (por exemplo `zyperos-x35s`) e suba todo o conteúdo desta pasta, incluindo a pasta `.github`.
2. No repositório: **Settings > Secrets and variables > Actions > New repository secret**. Nome: `UPDATE_SIGNING_KEY`. Valor: o texto inteiro do arquivo `update-signing-key.pem` que veio separado (não suba esse arquivo no repositório). Guarde uma cópia dele: sem ele, os aparelhos já gravados não aceitam mais atualizações.
3. **Settings > Actions > General > Workflow permissions**: marque *Read and write permissions*.
4. **Actions > Build and release > Run workflow**. O primeiro build leva algumas horas.
5. Quando terminar, os arquivos ficam em **Artifacts** do build; com `PUBLISH_RELEASES=true` (seção acima), também em **Releases**.

Sem o passo 2 o build funciona, mas a atualização pelo aparelho fica desligada naquela versão.

## Gravar e ligar

1. Baixe `ZyperOS-v<versão>-x35s.img.xz` (Artifacts do build ou Releases).
2. Grave num microSD com balenaEtcher, Rufus ou Raspberry Pi Imager (use um cartão separado do seu dArkOS).
3. Coloque no slot **TF1** e ligue. O primeiro boot prepara o cartão (cerca de um minuto) e mostra o tutorial.

Sem tecla MENU no X35S, o MENU do ZyperOS é o **R3** (apertar o analógico direito). Dá para trocar por L3 ou SELECT segurado em *MENU > System > Hotkeys > MENU Button*.

## Atualizar pelo aparelho

O X35S não tem Wi-Fi próprio: precisa de um adaptador Wi-Fi USB (como no R36S). Com Wi-Fi ligado, *MENU > System Update* procura a versão nova **nos Releases deste repositório** (o endereço do seu repositório é gravado na imagem durante o build). A atualização troca a pasta do ZyperOS no cartão e, quando preciso, o sistema inteiro (kernel e raiz) no segundo slot, com volta automática se a versão nova não subir.

Numeração: o ZyperOS `1.1.2` vira `1.1.200` aqui; uma correção só do port para a mesma versão é `1.1.201`, `1.1.202`... (os dois últimos dígitos são a revisão do port, `PORT_REV` em `config.env`). O `1.1.3` do ZyperOS será `1.1.300`.

O GitHub desliga workflows agendados depois de 60 dias sem movimento no repositório. Se isso acontecer, é só reativar em Actions ou rodar o workflow à mão.

## O que foi conferido e o que não foi

Conferido neste repositório, sem aparelho:

- o port aplica limpo sobre o ZyperOS v1.1.2 e sobre o `main` atual;
- os checks do próprio ZyperOS para um aparelho novo passam: `check-device-compile`, `check-devicegen`, `check-platform-hooks`, `check-plastron-flavors`, e `check-devices` (3740 de 3741; o que falta é uma linha numa tabela de testes que só existe no repositório do ZyperOS);
- o launcher, rodando no computador como X35S, desenha o tutorial e ensina o R3 como MENU;
- o kernel 7.1.2 com os patches do ZyperOS, o fragmento do RK3566, o driver do controle e o device tree do X35S **compila inteiro** (Image e .dtb);
- o script de boot é montado e os pacotes de atualização são gerados e assinados com a chave.

**Não** conferido (só um X35S responde):

- a imagem completa nunca foi compilada (leva horas; o primeiro build no GitHub Actions é o teste) e nunca deu boot;
- se a tela acende, se o som sai, bateria, carga, brilho, desligar;
- o sentido dos analógicos (dá para corrigir sem recompilar: `x35s-boot.txt` na partição `X35SBOOT`, linha `zy_stick_invert`);
- o segundo cartão (TF2), adaptadores Wi-Fi, atualização entre duas versões;
- PortMaster, cabo USB, limite de carga e HDMI: o código compila e os checks passam, mas nenhum foi usado de verdade.

## Se não ligar, o que me mandar

- **Tela preta total**: o U-Boot não carregou ou o kernel não subiu. Diga se o LED acende.
- **Texto na tela**: a imagem de teste mostra o log do kernel na tela até o sistema assumir. Uma foto do ponto onde parou resolve quase tudo.
- **Chegou ao launcher**: no cartão, pasta `.userdata/x35s/logs/` (aparece no computador). Mande os arquivos, e diga o que não funciona (botões, som, analógicos).

## O que esta versão tem e o que ficou de fora

Ligado nesta versão (tudo sem teste no aparelho):

- **PortMaster e ports** (64 bits), com o menu do ZyperOS por cima do port e MENU+START para sair. Ports de 32 bits ficaram de fora: dobram o tempo de build.
- **Transferência por cabo USB** (File Transfer e Flash Drive): a porta USB-C de carga vira dispositivo USB para o computador; a outra porta continua host, para o adaptador Wi-Fi. Qual tomada é qual controlador foi lido das árvores de dispositivo, não visto no aparelho.
- **Limite de carga** (80/85/90%): aparece no MENU se o kernel expuser o controle, como no Pixel 2 (mesmo chip de carga, RK817).
- **HDMI**, como experimento e desligado de fábrica: ligue com `zy_hdmi=1` no `x35s-boot.txt` (partição `X35SBOOT`). Só imagem, o som continua no aparelho. O ZyperOS não tem suporte a segunda tela, então com o cabo ligado a imagem pode ir para a TV, ficar no aparelho ou o sistema não subir; se der errado, apague a linha.

Fora:

- **Vibração**: nenhuma das árvores de dispositivo do X35S (mainline, ROCKNIX, dArkOS) tem motor de vibração. Sem o hardware, não há o que ligar. Se o seu aparelho vibra no sistema original, me diga, porque aí existe um pino que ninguém documentou.
- NES Player 2, Link Cable, Screen Colors e os efeitos do PICO-8 nativo (ligam depois de testados).
- O instalador oficial do ZyperOS não conhece o X35S: grave a imagem com um gravador comum.

## Como é por dentro

```
config.env                 qual ZyperOS usar e a revisão do port
keys/                      chave pública que assina as atualizações
overlay/                   arquivos do X35S, copiados para dentro do ZyperOS
  plastron/buildroot/board/x35s/   placa: device tree, fragmento do kernel,
                                   driver do controle, U-Boot, layout do cartão
  src/device/x35s_*        perfil, teclas, níveis, GPIO, desenho do tutorial
  diatom/port/x35s.*       o lado do emulador (Diatom)
  sd/x35s/                 script do cartão e dados do PortMaster
  tools/pkdev_x35s.c       hardware para o menu por cima dos ports
scripts/
  versions.sh              resolve a versão do ZyperOS e a do port
  apply-port.sh            coloca o port num checkout do ZyperOS
  make-defconfig.py        gera a configuração do Buildroot a partir da do G350
  build.sh                 baixa, aplica, compila e empacota
  pack-release.sh          imagem .xz e pacotes do System Update
  new-key.sh               gera outra chave de assinatura
.github/workflows/build.yml
```

O port só **acrescenta** arquivos. No ZyperOS ele mexe em cinco pontos pequenos (uma linha em `config/handhelds`, a linha da versão, um alvo no fim de `plastron/Makefile`, os dois endereços do System Update e a chave pública), e cada um é conferido: se o ZyperOS mudar um desses pontos, o build **para e diz qual**, em vez de gerar uma imagem errada. Quando isso acontecer (ou quando o ZyperOS mudar alguma interface interna que o port usa), o port precisa de um ajuste; "acompanhar toda versão sozinho" vale enquanto essas interfaces não mudarem.

Decisões principais:

- **Kernel**: o mesmo do ZyperOS (mainline 7.1.2 com os patches do ROCKNIX), mais o que o RK3566 precisa. Device tree: o do Powkiddy X55 do kernel mainline com as diferenças do X35S do ROCKNIX.
- **Controle**: o ZyperOS lê botões e analógicos de um único dispositivo; no X35S os analógicos ficam em 4 canais ADC separados, então há um driver pequeno (`zyperos,adc-joypad`) que junta tudo.
- **U-Boot**: o binário mainline 2026.01 do ROCKNIX que a adaptação do dArkOS já usa no X35S (sabidamente liga o aparelho). Ver `overlay/plastron/buildroot/board/x35s/bootloader/README.md`.
- **Cartão**: o SD de boot é `mmcblk0`, como nos outros aparelhos do ZyperOS.

## Créditos e licenças

- [ZyperOS](https://github.com/tarikbc/ZyperOS), de tarikbc, GPL-3.0. Os arquivos em `overlay/src` e `overlay/sd` são derivados dos dele (GPL-3.0); `overlay/diatom` é MPL-2.0; os arquivos de kernel são GPL-2.0.
- [ROCKNIX](https://github.com/ROCKNIX/distribution): device tree do X35S, driver de painel e U-Boot.
- Adaptação do dArkOS para o X35 de AveyondFly (`gleysonwise-arch/darkos_x35-by-AveyondFly`): fatos de hardware e o binário do U-Boot.
- "ZyperOS" e o Zyper são marcas do projeto original. Este é um port não oficial, sem vínculo com o autor (ver "Nome e marca").
