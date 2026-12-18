# TP_Programmation_systeme_Imane_Claire
**Binôme : Imane Ait Khorsa et Claire Mestre Pincho**

## Objectif du TP
Développer en C un mini-shell appelé `enseash`, capable de lancer
des commandes et d’afficher leur code de retour et leur temps d’exécution.

## Utilisation de l’IA

Nous avons utilisé Gemini en mode « apprentissage » quand on sentait vraiment le besoin , afin d'obtenir des explications plutôt que du code tout fait (notamment pour la question 6).


## Question 1 – Affichage du message d’accueil et du prompt
Nous utilisons write pour afficher le message d’accueil, puis le prompt enseash % sur la sortie standard (STDOUT_FILENO). Le prompt se termine par un espace, sans retour à la ligne, pour que l’utilisateur puisse saisir sa commande à la suite dès la question 2.


**Résultat obtenu dans le terminal**
<img width="811" height="273" alt="image" src="https://github.com/user-attachments/assets/04828e48-b6d8-4447-8d3b-0ebb3cbdb4ab" />

## Question 2 – Lecture et exécution de commandes simples en boucle

**a – Lecture de la commande**
Nous utilisons read pour lire ce que l’utilisateur tape après le prompt enseash %. La saisie est stockée dans le tableau command, et read_bytes indique le nombre d’octets lus. Pour vérifier que la lecture fonctionne, on réaffiche la saisie avec write.
<img width="938" height="204" alt="image" src="https://github.com/user-attachments/assets/67b8fb8b-0214-43a0-b290-98bd00ae4b32" />
On a tapé `test` après le prompt `enseash %`, puis le programme a réaffiché `test` à la ligne suivante, ce qui confirme que la saisie a bien été lue.
**b - Exécution d’une commande simple (sans argument)**
On reprend la saisie de la question 2a pour exécuter une commande sans argument. Par exemple, quand on tape date puis Entrée, le tableau command contient aussi le retour à la ligne \n. On le remplace par \0 pour que le nom transmis à execlp() soit exactement date. Si l’utilisateur appuie seulement sur Entrée, la commande est vide et on termine sans créer de processus.

On appelle ensuite fork() pour créer un processus fils. On fait ce choix parce que execlp() remplace le programme qui l’appelle. En l’appelant dans le fils, on peut donc lancer date tout en gardant enseash dans le processus père.

Après fork(), la valeur de pid permet de distinguer les deux processus. Dans le fils, pid vaut 0 : il appelle execlp() pour exécuter la commande. Si elle démarre, c’est le programme date qui affiche la date dans le terminal. Si elle ne peut pas être lancée, le fils affiche un message d’erreur et se termine. Dans le père, pid contient le numéro du fils : le père utilise ce numéro dans waitpid() pour attendre sa fin.
- Processus père (enseash) : il lit la commande, remplace le retour à la ligne \n par \0, puis crée un fils avec fork(). Il attend ensuite la fin du fils avec waitpid().
- Processus fils (pid == 0) : il lance la commande avec execlp(). Si on tape date, le fils devient le programme date et affiche la date du jour. Si la commande ne peut pas être lancée, le fils affiche un message d’erreur et se termine.

<img width="936" height="205" alt="image" src="https://github.com/user-attachments/assets/b793e11e-487f-491d-9c29-78c1932b00a6" />

On a tapé date après le prompt enseash %. La date et l’heure se sont affichées, ce qui confirme que notre shell a bien exécuté la commande.

**c- Retour au prompt enseash % et attente de la commande suivante.**
Nous avons ajouté une boucle `while (1)` pour pouvoir saisir plusieurs commandes à la suite. Le message d’accueil s’affiche une seule fois, avant la boucle. Après chaque commande, le processus père attend la fin du processus fils avec `waitpid()`, puis le prompt `enseash % ` s’affiche à nouveau.

<img width="934" height="399" alt="image" src="https://github.com/user-attachments/assets/8e003a78-6190-477a-abab-cee3bd81c3c5" />
Nous avons testé ce fonctionnement en exécutant successivement date et ls. Le prompt est réapparu après chaque commande, sans avoir à relancer le shell.

### Question 3 – Sortie du shell avec `exit` ou `Ctrl+D`

- **Commande `exit`** — Nous utilisons `strncmp()` pour reconnaître la commande `exit` avant l’appel à `fork()`. Le shell quitte alors la boucle avec `break`, sans créer de processus fils.
- **Raccourci `Ctrl+D`** — Lorsque la ligne est vide, `Ctrl+D` indique une fin de saisie. `read()` renvoie alors `0`, ce qui permet de quitter la boucle.
- **Message de sortie** — Nous avons placé le `write()` après la boucle pour afficher `Bye bye...` une seule fois dans les deux cas.

<img width="926" height="265" alt="image" src="https://github.com/user-attachments/assets/2951b8ad-b844-4109-8b3a-37f546c281d3" />
<img width="926" height="157" alt="image" src="https://github.com/user-attachments/assets/6f39d619-318d-4423-a4fa-888e6fd9634e" />

Lors du premier test, nous avons exécuté la commande `date`, puis saisi `exit` pour quitter le shell. Lors du second test, nous avons appuyé sur **Ctrl+D** alors que la ligne de commande était vide. `read()` a alors renvoyé `0`, ce qui a entraîné la sortie de la boucle. Sur la deuxième capture, `Bye bye...` apparaît sur la même ligne que le prompt, car **Ctrl+D** ne provoque pas de retour à la ligne. Dans les deux cas, le shell a affiché le message de sortie et rendu la main au terminal.

### Question 4 – Affichage du code de retour ou du signal de la commande précédente dans le prompt
Nous avons remplacé `waitpid(pid, NULL, 0)` par `waitpid(pid, &status, 0)` pour que le processus père récupère le statut de fin du fils. Si le fils se termine en renvoyant un code, nous le récupérons avec `WEXITSTATUS()`. S’il est terminé par un signal, nous récupérons le numéro du signal avec `WTERMSIG()`. Nous préparons ensuite le nouveau prompt avec `snprintf()` et l’affichons avec `write()` au tour suivant.

**Résultat obtenu dans le terminal**
<img width="1143" height="223" alt="image" src="https://github.com/user-attachments/assets/5085b04d-d0bf-49bc-9db2-782271bf7799" />
Le statut affiché correspond à la commande précédente. Sur la capture, `[exit:1]` est donc le résultat de `false`, affiché juste avant la saisie de `cat`.

### Question 5 – Mesure et affichage du temps d’exécution

Nous utilisons `clock_gettime()` avec `CLOCK_MONOTONIC` pour mesurer le temps écoulé. Le processus père relève un premier instant juste avant `fork()`, puis un second après `waitpid()`, quand le fils a terminé. Nous calculons la différence, la convertissons en millisecondes et l’ajoutons au statut dans le prompt suivant avec `snprintf()`.

**Résultat obtenu dans le terminal**
<img width="1141" height="293" alt="image" src="https://github.com/user-attachments/assets/ba1a8204-f50b-4bca-808d-da8c265115f3" />

Le second `cat` a été arrêté par `SIGKILL` (signal 9). Pour `cat`, la durée mesurée inclut aussi le temps passé à attendre une saisie dans le terminal.

### Question 6 – Exécution de commandes avec des arguments

Nous avons ajouté un découpage de la saisie avec `strtok()`. Les mots séparés par des espaces ou des tabulations sont rangés dans le tableau `args`. Le premier mot correspond au nom du programme, et un `NULL` marque la fin du tableau. Le processus fils utilise ensuite `execvp(args[0], args)` pour lancer le programme avec ses arguments.

**Résultat obtenu dans le terminal**
<img width="1138" height="494" alt="image" src="https://github.com/user-attachments/assets/faed587f-5af6-447e-8f1e-94886ce50c66" />

 La commande a affiché la liste détaillée des fichiers et dossiers, y compris les éléments cachés comme `.git`. Le prompt suivant indique `[exit:0\|4ms]`. |
### Question 7 – Redirection de l’entrée et de la sortie standard

Le but est de permettre à une commande de lire son entrée depuis un fichier avec `<` ou d’écrire sa sortie dans un fichier avec `>`.

**Piste envisagée**

Le shell repérerait les symboles `<` et `>` ainsi que les noms des fichiers associés. Il les retirerait ensuite de la liste des arguments transmis à `execvp()`.

Dans le processus fils, juste avant `execvp()`, nous ouvririons le fichier avec `open()`, puis utiliserions `dup2()` pour le relier à l’entrée ou à la sortie standard. Ainsi, la redirection s’appliquerait seulement à la commande lancée.

- `ls > filelist.txt` écrirait la liste des fichiers dans `filelist.txt`.
- `wc -l < filelist.txt` lirait `filelist.txt` et afficherait son nombre de lignes.

Notre README se conclut ici.
