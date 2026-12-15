# P00 — Procédure de preuve sur deux téléphones : ARM64 et transport

Version corrigée par l'audit G00 du 2026-12-15. **Statut : NOT RUN, aucun téléphone disponible.**

| Partie | Objet | Peut être exécutée dès l'arrivée des téléphones ? |
|---|---|---|
| A | Déterminisme et performance ARM64 | **Oui.** Étapes 1 à 3 vérifiées depuis un dépôt propre ; étapes 4 à 6 non exécutées sur téléphone |
| B | Transport sans Internet | **Non.** La sonde n'existe pas et sa construction attend une décision (voir B.1) |

## Prérequis

**Téléphones**
- Deux appareils de marques différentes, Android 8.0 ou plus récent, batterie à 50 % ou plus.
- Débogage USB activé et ordinateur autorisé sur chaque appareil.
- ABI `arm64-v8a` présente (vérifiée à l'étape 4).
- Pour la partie B avec Nearby : services Google Play installés.

**Poste Windows**
- Git Bash, avec `git`, `python` et `adb` dans le PATH.
- Variable `ANDROID_HOME` pointant vers le SDK, avec NDK 28.2.13676358 et CMake 3.22.1.
- Connexion Internet pour l'étape 2 seulement.
- Environ 1 Go libre.

## Partie A : déterminisme ARM64

Toutes les commandes se lancent depuis la racine du dépôt, dans Git Bash.

```bash
# 1. Vérifier le poste
git rev-parse HEAD && git status --short          # noter le SHA ; aucune modification attendue dans tools/
ls "$ANDROID_HOME/ndk/28.2.13676358" "$ANDROID_HOME/cmake/3.22.1" > /dev/null && adb version && python --version

# 2. Récupérer les moteurs aux commits épinglés
bash tools/engine_eval/fetch_cores.sh             # attendu : 6 lignes [fetch] ou [ok], code 0

# 3. Compiler pour ARM64 (le dossier doit exister avant)
mkdir -p build/engine_eval
bash tools/engine_eval/build_android.sh arm64-v8a # attendu : 6 lignes OK align=0x4000, code 0

# 4. Identifier les téléphones
adb devices -l                                    # deux lignes "device" ; "unauthorized" = autoriser sur l'écran
S1=<numéro de série 1>; S2=<numéro de série 2>
RES=tools/engine_eval/results/raw
for n in 1 2; do s=$([ $n = 1 ] && echo $S1 || echo $S2); mkdir -p $RES/phone$n
  for p in ro.product.manufacturer ro.product.model ro.build.version.release ro.build.version.sdk \
           ro.build.fingerprint ro.product.cpu.abilist ro.soc.model; do
    echo "$p=$(adb -s $s shell getprop $p | tr -d '\r')"; done > $RES/phone$n/device.txt
  echo "page_size=$(adb -s $s shell getconf PAGE_SIZE | tr -d '\r')" >> $RES/phone$n/device.txt
done
grep abilist $RES/phone*/device.txt               # chaque ligne doit contenir arm64-v8a, sinon arrêter

# 5. Exécuter la matrice FCEUmm sur chaque téléphone (écran allumé, branché)
python -I tools/engine_eval/run_eval.py run --cores fceumm --bin-dir build/engine_eval/android-arm64-v8a --platform phone1 --adb $S1 --out $RES/phone1; echo "exit=$?"
python -I tools/engine_eval/run_eval.py run --cores fceumm --bin-dir build/engine_eval/android-arm64-v8a --platform phone2 --adb $S2 --out $RES/phone2; echo "exit=$?"

# 6. Comparer (résultat du téléphone en premier, sinon un code 1 trompeur apparaît)
REF=docs/reports/evidence/P00/engine_eval_windows-x64-msvc.json
python -I tools/engine_eval/run_eval.py compare $RES/phone1/summary.json $RES/phone2/summary.json; echo "exit=$?"
python -I tools/engine_eval/run_eval.py compare $RES/phone1/summary.json $REF; echo "exit=$?"
python -I tools/engine_eval/run_eval.py compare $RES/phone2/summary.json $REF; echo "exit=$?"
```

### Verdict de la partie A

| Verdict | Condition |
|---|---|
| **PASS** | Étape 5 : code 0 sur les deux téléphones, avec D1, D2, R1, R2, X1 et F1 en PASS, et `iters` = 3000 dans F1. **Et** étape 6 : trois fois `IDENTICAL`, code 0 |
| **FAIL** | Un test s'est exécuté et a échoué, ou une comparaison affiche `DIFF` |
| **NOT RUN** | Erreur de liaison avec le téléphone : tous les tests affichent FAIL avec le code `-998`. Corriger la connexion et recommencer |

- `compare` ne lit que les empreintes, pas les verdicts. Les deux étapes sont donc nécessaires.
- B1 mesure la performance et ne compte pas comme un PASS. Comparer ses valeurs aux seuils de `05_MATRICE_APPAREILS_ET_METRIQUES.md` : frame p95 ≤ 4 ms et rollback p95 ≤ 8 ms.
- Un FAIL de déterminisme rouvre ADR-001.

### Preuves à conserver

Copier dans `docs/reports/evidence/P00/` les deux `summary.json` et les deux `device.txt`. **Avant tout commit, remplacer le numéro de série** (champ `adb_serial`) par `phone1` ou `phone2`. Noter aussi la date, le SHA, l'état de la batterie et la durée.

## Partie B : transport sans Internet

### B.1 Décision préalable

Les documents se bloquaient mutuellement : la sonde attendait le choix du transport (ADR-003), et ce choix attendait les mesures de la sonde.

**Décision demandée au propriétaire (RD-008) :** autoriser une sonde d'évaluation interne, jamais distribuée, sur des transports nommés. Cette autorisation ne vaudrait pas choix du transport. Sans elle, la partie B reste BLOCKED.

### B.2 Ce que la sonde doit fournir

- Rôles hôte et client, avec code d'authentification affiché des deux côtés.
- Échange de 16 octets à 60 Hz pendant 5 minutes.
- Export CSV : une ligne par événement, horodatée par l'horloge monotone du téléphone qui mesure.
- Événements : `connect_tap`, `authenticated`, `ping`, `pong`, `link_lost`, `radio_on`, `reconnected`.

### B.3 Conditions

- Aucun accès Internet : mode avion, puis Wi-Fi et Bluetooth réactivés à la main. Vérifier qu'une page web ne s'ouvre pas.
- Permissions déjà accordées ; distance de 1 m sauf mention contraire.
- Un seul transport par série. Noter les radios actives.

### B.4 Mesures et seuils

Les seuils de B1, B2 et B3 reprennent ADR-003. **Les autres règles sont proposées par l'audit et restent à approuver (RD-005).**

| # | Scénario | Essais | Début → fin du chronomètre | PASS si |
|---|---|---|---|---|
| B1 | Connexion | 30 | `connect_tap` → `authenticated` | 30 réussites sur 30 et p95 ≤ 10 s |
| B2 | Ping à 60 Hz, 5 min | 3 sessions, au moins 1 000 pings chacune | `ping` → `pong` | RTT p95 ≤ 30 ms à chaque session. Gigue et pertes rapportées, sans seuil en P00 |
| B3 | Coupure de 5 s : mode avion activé puis désactivé sur le client | 10 | `radio_on` → `reconnected` | 10 reprises sur 10, chacune en 5 s ou moins |
| B4 | 1 m, 5 m, 10 m, puis un mur | 3 sessions par cas | comme B2 | Rapporté, sans seuil en P00 |
| B5 | Aucun Internet, radios réactivées à la main | 3 | — | 3 connexions sur 3 |

- **p95** : valeur de rang ⌈0,95 × n⌉ dans la liste triée, soit la 29e sur 30.
- **Pourquoi 30 sur 30** : le seuil est de 98 %, et 29 sur 30 ne donne que 96,7 %. Même 30 sur 30 ne démontre pas statistiquement 98 % ; la preuve complète, sur au moins 100 essais, reste due en P04.

### B.5 Verdict

- **PASS** pour un transport : B1, B2, B3 et B5 satisfaits.
- **FAIL** : au moins un de ces critères mesuré et non satisfait. Passer au transport suivant d'ADR-003.
- **Faisabilité transport de G00 constatée** : au moins un transport en PASS, compatible avec la réponse du juriste.
- **NOT RUN** : mesure absente ou conditions B.3 non respectées. **Aucun chiffre estimé ne remplace une mesure.**

Consigner chaque série avec `templates/FICHE_TEST.md` : modèles, Android, build, radios, distance, durée, fichiers CSV.
