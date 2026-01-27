# Cours
Bare metal : Aucun software par-dessus le hardware.
**Hardware** :
1. Des cœurs : pour les processus
2. De la mémoire
3. Des périphériques : Pour des services supplémentaires (WIFI, bluetooth, etc)

Nous n'allons pas utiliser de vrai board (machine), mais nous allons utiliser un hyperviseur qui émule la machine, QEMU dans notre cas.
### Linker Script

#### Code/Data Memory Layout

<p style="color:red;">À revoir !!</p>
Board Memory :
- Code region : le stockage du code
- Data region : le stockage des variables initialitsées
- BSS Region : Les variables non initialisées, les process vont l'initialiser à 0
- Stack Region 

Lorsqu'un processeur démarre, il commence par consulter ce qui est à l'adresse 0x0, c'est donc à cet endroit qu'il faut faire rediriger vers l'initialisation du kernel (boot).

<p style="color:red;">Revoir la diapo et tous les termes (GDB, GNU, kernel, linkerScript, etc)</p>
[[Glossaire#GNU|GNU]]
[[Ressource#GDB|GDB]]
[[Glossaire#kernel|Kernel]] = noyau de système d'exploitation
[[Glossaire#Linker Script|LinkerScript]]
<p style="color:red;">Comprendre l'hardware (32 bit et autres)</p>
Lorsqu'on dit qu'un système est 32bit, c'est que ses [[Glossaire#Word|word]] ont une taille de 32 bit. Voir pour des précisions [ici](https://www.reddit.com/r/computerscience/comments/19e4nzy/how_exactly_do_8bit16bit_32bit_etc_cpus_differ/?show=original).
# Worklog

## Sommaire
- [[#Réponse|Réponse Worklog]]
- [[Glossaire]]
- [[Ressource]]
## Réponse

> What should the configuration of the GNU toolchain and the configuration of the QEMU be correlated ?

Car C est compilé pour une architecture de processeur spécifique (ARM ou intel) donc il faut que QEMU soit la même architecture que la GNU toolchain.

> How are they correlated? What options need to be the same or similar?

Le CPU et la mémoire.

``` C
$(QEMU) -M $(MACHINE) -cpu $(QCPU) -m $(MEMORY) $(VGA) $(SERIAL) -device loader,file=$(BUILD)/kernel.elf
```

> Look at the correct linker script for the board `versatile`.
> Explain the different sections  
> Explain why the linker script is "versatile" specific?  
> Make sure they are compatible with the memory map

[[DUI0225D_versatile_application_baseboard_arm926ej_s_ug-1.pdf|Lien Doc]] -> Slide 142