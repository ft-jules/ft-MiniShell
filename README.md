# minishell

Un shell en C, dans l'esprit de bash. Projet du cursus 42 Paris, fait en
binôme avec Ali Siavoshi Fard ([@ft-Ali](https://github.com/ft-Ali)).

La ligne tapée passe par quatre étapes : l'expander remplace les variables,
le lexer découpe en tokens en respectant les guillemets, le parser construit
la liste des commandes avec leurs redirections, puis l'exécution crée les
processus et branche les pipes.

## Compilation et lancement

Il faut readline (`libreadline-dev` sur Ubuntu).

```sh
make
./minishell
```

## Ce qui est géré

- lancement des programmes par le `PATH`, ou par chemin relatif ou absolu
- pipes `|`
- redirections `<`, `>`, `>>`, et heredoc `<<`
- guillemets simples (rien n'est interprété) et doubles (seul `$` l'est)
- variables d'environnement, et `$?` pour le code de retour de la dernière commande
- `ctrl-C`, `ctrl-D` et `ctrl-\` comme dans bash en mode interactif
- historique des commandes
- builtins : `echo` avec `-n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`

Pas géré, comme le permet le sujet : `cd -`, les `;`, `&&` et `||`, et
l'expansion des variables à l'intérieur d'un heredoc.

## Fuites mémoire

readline garde de la mémoire allouée jusqu'à la fin du programme, ce qui n'est
pas une fuite de minishell. `ignore_readline.supp` la masque pour valgrind :

```sh
valgrind --leak-check=full --suppressions=ignore_readline.supp ./minishell
```

## Organisation

```
srcs/main.c        boucle principale : lire, étendre, découper, parser, exécuter
srcs/expander/     remplacement des variables et de $?
srcs/lexer/        découpage en tokens, guillemets
srcs/parser/       commandes, arguments et redirections
srcs/exec/         processus, pipes, redirections, heredoc
srcs/builtins/     les sept builtins
srcs/env/          l'environnement, gardé en liste chaînée
libft/             notre libft, avec get_next_line et ft_printf
```
