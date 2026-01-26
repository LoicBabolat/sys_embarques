# Cours
Bare metal : Aucun software par-dessus le hardware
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


<p style="color:red;">Voir le make file et comprendre ce que c'est !!</p>
<p style="color:red;">Revoir la diapo et tous les termes (GDB, GNU, kernel, linkerScript, etc)</p>
<p style="color:red;">Comprendre l'hardware (32 bit et autres)</p>

# Projet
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
