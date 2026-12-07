# extract/

Put your own legally dumped ROM here. Nothing in this directory except this
README is tracked by Git.

| Version | File name                 | SHA-1                                      |
| ------- | ------------------------- | ------------------------------------------ |
| `eur`   | `baserom_sasr_eur.nds`    | `8e89863a57e67aedb4cdfa637bc703adfae170ea` |

`eur` is *Sonic & Sega All-Stars Racing (Europe) (En,Fr,De,Es,It)*, game code `CS3P`,
ROM version byte `0x00`. Other regions/revisions (USA `CS3E`, Japan) are not
configured yet. Do not rename a different revision to the name above: the
tooling checks the SHA-1 and refuses to continue.

`python tools/project.py extract eur` populates `extract/eur/` from the ROM.
