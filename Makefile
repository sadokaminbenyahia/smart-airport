CC      := gcc
CFLAGS  := -std=c11 -D_GNU_SOURCE -Wall -Wextra -O2 -g -pthread \
           -Icommon -Inode_a_edge -Inode_c_decision -Inode_d_passagers
LDLIBS  := -pthread -lrt -lm
BUILD   := build

COMMON  := common/protocole.c common/net.c common/rt.c common/horloge.c common/tache.c \
           common/file.c common/journal.c common/graphe.c common/config.c \
           common/reseau.c
NOEUDS  := node_a_edge/main.c node_a_edge/routage.c node_a_edge/vols.c node_a_edge/gates.c \
           node_a_edge/tasks.c node_c_decision/decision.c node_d_passagers/passagers.c
HEADERS := $(wildcard common/*.h node_a_edge/*.h node_c_decision/*.h node_d_passagers/*.h)

.PHONY: all test check m1 ia m2 m3 m4 m5 m6 m7 m8 demo ui charge fin fin-complet rapport archive clean

all: $(BUILD)/airport $(BUILD)/rt_check $(BUILD)/test_protocole $(BUILD)/test_gates $(BUILD)/sched \
     $(BUILD)/test_bande $(BUILD)/banc_reseau

# Programme principal : noeuds A, C et D (--role all)
$(BUILD)/airport: $(COMMON) $(NOEUDS) $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) $(COMMON) $(NOEUDS) -o $@ $(LDLIBS)

# E0 : verification de l'environnement temps reel
$(BUILD)/rt_check: tests/rt_check.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

$(BUILD)/test_protocole: tests/test_protocole.c common/protocole.c $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) tests/test_protocole.c common/protocole.c -o $@ $(LDLIBS)

# M4 : concurrence sur les portes et les bus
GATES_SRC := tests/test_gates.c node_a_edge/gates.c common/config.c common/graphe.c              common/rt.c common/horloge.c
$(BUILD)/test_gates: $(GATES_SRC) $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) $(GATES_SRC) -o $@ $(LDLIBS)

# M5 : banc d'ordonnancement RM, DM, EDF sur un coeur
SCHED_SRC := node_a_edge/sched.c common/rt.c common/horloge.c
$(BUILD)/sched: $(SCHED_SRC) $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) $(SCHED_SRC) -o $@ $(LDLIBS)

# M6 : ordre de reveil sur un semaphore selon la bande IA
BANDE_SRC := tests/test_bande.c common/rt.c common/horloge.c
$(BUILD)/test_bande: $(BANDE_SRC) $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) $(BANDE_SRC) -o $@ $(LDLIBS)

# M7 : latence et pertes d'une liaison en fonction du debit
BANC_SRC := tests/banc_reseau.c common/net.c common/protocole.c common/rt.c common/horloge.c
$(BUILD)/banc_reseau: $(BANC_SRC) $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) $(BANC_SRC) -o $@ $(LDLIBS)

$(BUILD):
	mkdir -p $@

test: $(BUILD)/test_protocole
	./$(BUILD)/test_protocole

check: $(BUILD)/rt_check
	sudo ./$(BUILD)/rt_check

# M1 : reception des evenements de TU701 (version du M1, voir scripts/run_m1.sh)
m1: $(BUILD)/airport
	./scripts/run_m1.sh

# M2 : donnees, entrainement, noeud B et son test
PY ?= $(HOME)/.venvs/smart-airport/bin/python

ia:
	$(PY) cloud/generate_data.py
	$(PY) cloud/train.py

m2:
	./scripts/run_m2.sh

# M3 : TU701 de bout en bout (A, C, D en SCHED_FIFO) puis IA coupee ; root requis
m3: $(BUILD)/airport
	./scripts/run_m3.sh

# M4 : banc d'essai des portes et des bus, puis trace dans airport
m4: $(BUILD)/airport $(BUILD)/test_gates
	./scripts/run_m4.sh

# M5 : analyse, simulation, executions reelles (root), tableaux et chronogrammes
m5: $(BUILD)/sched
	./scripts/run_m5.sh

# M6 : bande IA, ordre fixe contre ordre guide, IA coupee et lente (root)
m6: $(BUILD)/airport $(BUILD)/test_bande
	./scripts/run_m6.sh

# M7 : A, C, D en processus separes relies par TCP ; latence en fonction du debit (root)
m7: $(BUILD)/airport $(BUILD)/banc_reseau
	./scripts/run_distrib.sh

# M8 : demonstration d'une commande (B, A, C, D, injecteur, chronologie) ; SC=scenario
SC ?= demo_prof
demo: $(BUILD)/airport
	./scripts/run_all.sh $(SC)

# Interface de demonstration : http://localhost:8080 (root pour SCHED_FIFO)
ui: $(BUILD)/airport
	python3 ui/serveur.py

charge:
	$(PY) sim/generer_charge.py

# M8 : repetitions des scenarios et surcharge (root, environ 8 min)
m8: $(BUILD)/airport
	./scripts/run_m8.sh

# FIN : compilation depuis zero, tests, demo_prof repetee 3 fois (root, environ 1 min)
fin:
	./scripts/validation.sh

# FIN : idem, puis chaque etape M1 a M8 relancee sur une copie du depot (root, environ 25 min)
fin-complet:
	./scripts/validation.sh --complet

# FIN : rapport assemble (rapport/rapport.html, puis PDF si un navigateur est disponible)
rapport:
	$(PY) tools/assembler_rapport.py

# FIN : archive du livrable (code, donnees, generateurs, modele, resultats, rapport)
archive:
	./scripts/archiver.sh

clean:
	rm -rf $(BUILD)
