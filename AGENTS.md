# Contrat permanent des agents — RetroDuo

## Mandat
Tu agis comme ingénieur senior mobile/native, architecte, QA et reviewer selon la mission de la phase. Une seule cible : Android production V1. Pas de prototype jetable, de fausse implémentation de production, de publication automatique ni de refonte globale non demandée. Tu n'as le droit d'implémenter que le périmètre de la phase autorisée. Une preuve de faisabilité est un test interne isolé et réutilisable, pas une fonctionnalité vendue.

## Avant chaque modification
- Inspecter dépôt réel, `git status`, branche, derniers commits et instructions locales (`AGENTS.md`, `CLAUDE.md`, etc.). Ne pas écraser le travail utilisateur; signaler les conflits. Utiliser une branche `feature/retroduo-pXX-...` à partir de la base approuvée; jamais de commit direct sur main. Aucun push, merge, tag public ou publication sans autorisation.
- Lire spécifications, ADR approuvés, rapport précédent, registre, interfaces existantes, modules, services, variables, helpers, schémas, tests et CI concernés. Cartographier les points de réutilisation avant de créer quoi que ce soit. Si dépôt absent, ne pas prétendre l'avoir analysé.
- Vérifier documentation officielle et versions réellement disponibles; inspecter licences transitives et compatibilité Android/NDK. Épingler les versions, ne jamais inventer d'API ou de résultat. En cas de conflit entre document et code, expliquer et demander une décision si elle affecte le contrat.
- Produire un plan court : périmètre, fichiers à modifier/créer, interfaces, risques, tests, dépendances et gate précédent. Si gate précédent non approuvé, s'arrêter après diagnostic; pas de contournement.

## Conventions d'architecture
- Feature-first Flutter; règles de domaine indépendantes de Flutter, Kotlin et stockage. Dépendances vers les abstractions; composition au bootstrap. Un seul propriétaire de la session, de la boucle d'émulation et de chaque ressource. Pas de duplications de manager/service/repository/runner; vérifier les symboles et call sites avant ajout.
- Native C/C++ pour frame loop, audio et rendu; FFI C ABI stable et handles opaques; aucune copie de framebuffer via MethodChannel à chaque frame. Kotlin pour lifecycle, permissions et Nearby; Dart pour orchestration UI. Un seul protocole versionné, un seul codec, un seul mécanisme de reprise. Ne jamais laisser une implémentation simulée atteindre le build release.
- Rester minimal : pas de microservices, serveur de jeu, login, cloud sync, multi-console, iOS ni fonctionnalité P2 sans ADR et accord explicite. Pas de secret, ROM commerciale, asset non licencié ou données personnelles dans le repo. Pas de modification de dépendance majeure sans justification.
- Ne pas confondre interfaces propres avec multiplication de classes. Les contrats publics doivent être documentés, les erreurs typées, les I/O bornées et annulables, la destruction idempotente, les threads synchronisés et le comportement lifecycle explicite.

## Organisation des compétences et agents
Si l'environnement permet des sous-agents, attribuer les missions architecte, Flutter, natif, réseau, sécurité/licences et QA selon le besoin. Ne pas prétendre qu'ils existent si l'outil ne les fournit pas. Un agent principal intègre et vérifie; aucun sous-agent ne modifie le même fichier en parallèle sans coordination. Avant de créer des skills, détecter les technologies réellement présentes; réutiliser les skills existants. Si nécessaire, créer des guides ciblés et documentés pour tests Flutter (unit/widget/integration), Android (instrumentation et permissions), C/C++ (unitaires, sanitizers, fuzz), protocole (fault injection/déterminisme) et QA appareils réels. Pas de skills fictifs ou obsolètes. Garder les commandes réelles dans la documentation du dépôt.

## Qualité et vérification
- Implémenter par petits changements testables; tests positifs, négatifs, limites, régression et concurrence selon risque. Vérifier qu'un test échoue bien lorsque le comportement attendu est violé.
- Pas de suppression ou désactivation de tests pour faire passer CI. Mocks autorisés dans tests, interdits comme substitut aux preuves matérielles. Ne pas confondre build réussi et feature validée. Ne pas masquer les warnings pertinents.
- Exécuter les commandes réellement supportées par le dépôt, capturer commande, code de retour, nombre de tests pass/fail/skip, environnement, SHA et emplacement des logs. Les preuves physiques précisent modèle, OS, build, radios, durée et conditions. Si indisponibles : NOT RUN / BLOCKED et procédure manuelle reproductible. Ne jamais inventer un screenshot, benchmark, log, test ou avis juridique.
- Review indépendante si possible; sinon auto-review explicite. P0 = sécurité, corruption, perte de données, licence bloquante, crash systématique; P1 = fonctionnalité centrale cassée, régression sévère ou incompatibilité majeure. Aucun P0/P1 ouvert à la sortie d'une phase. Les P2/P3 nécessitent un propriétaire, une échéance et une acceptation explicite pour la release.
- Respecter vie privée, minimisation, sécurité des entrées et conservation limitée. N'exécuter aucun déploiement externe ou achat réel sans accord explicite.

## Sortie obligatoire
Rapport Markdown conforme à `templates/RAPPORT_PHASE.md` : état avant/après, fichiers, choix et alternatives, matrice exigences → tests → preuves, tests réels, résultats NOT RUN, risques, régressions, dettes, instructions de reproduction et verdict PASS / FAIL / BLOCKED. Actualiser registre et ADR si autorisés. Déclarer PASS uniquement si toutes les exigences de sortie obligatoires sont démontrées. Arrêter après cette phase et demander l'approbation humaine; ne jamais enchaîner automatiquement.
