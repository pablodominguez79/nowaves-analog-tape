# NOWAVES ANALOG TAPE 1.0

Audio Unit estéreo para macOS 10.12.6 (Intel), Ableton Live 10.
Este pacote é código-fonte: o `.component` é gerado num Mac pela nuvem (GitHub Actions).
Ainda não foi compilado em macOS nem testado no 10.12.6.

## Gerar o plugin
1. Crie um repositório no GitHub e envie o conteúdo desta pasta, incluindo a pasta oculta `.github`.
2. Abra a aba **Actions** e espere o build "Build AU for macOS 10.12" terminar.
3. Baixe o artefato **NOWAVES_AU** e descompacte.

## Instalar
1. Copie `NOWAVES ANALOG TAPE.component` para `~/Library/Audio/Plug-Ins/Components/`
   (no Finder: Ir > Ir para a Pasta).
2. No Terminal:
   `xattr -cr ~/Library/Audio/Plug-Ins/Components/"NOWAVES ANALOG TAPE.component"`
3. Reinicie o Mac.
4. No Live: Preferences > Plug-Ins > ligue "Use Audio Units" e faça o rescan.

Para validar: `auval -v aufx Nwtp Nwvs`

## Notas
- Saturação leve com caráter de fita, não é emulação física de um gravador.
- Os medidores mostram pico, não VU calibrado.
- JUCE 7.0.12 (licença GPL ou comercial: veja os termos antes de distribuir ou vender).
