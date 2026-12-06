/* AI Smart Airport : rejoue une execution etape par etape (ui/serveur.py fournit les donnees). */
"use strict";

const $ = (s) => document.querySelector(s);
const SVG = "http://www.w3.org/2000/svg";
const EXPORT = window.DONNEES_EXPORT || null;

/* ------------------------------------------------------------------ */
/* Outils                                                              */
/* ------------------------------------------------------------------ */
function fmt(x, n = 1) {
  if (x === null || x === undefined || x === "" || isNaN(Number(x))) return "—";
  return Number(x).toLocaleString("fr-FR", { minimumFractionDigits: n, maximumFractionDigits: n });
}
function esc(s) {
  return String(s ?? "").replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
}
function el(nom, attrs = {}, parent = null) {
  const e = document.createElementNS(SVG, nom);
  for (const [k, v] of Object.entries(attrs)) e.setAttribute(k, v);
  if (parent) parent.appendChild(e);
  return e;
}
function texteSvg(parent, x, y, txt, cls) {
  const t = el("text", { x, y, class: cls }, parent);
  t.textContent = txt;
  return t;
}
function hms(sec) {
  const s = Math.round(sec);
  return [Math.floor(s / 3600), Math.floor(s / 60) % 60, s % 60].map((v) => String(v).padStart(2, "0")).join(":");
}
function sec(h) {
  const m = /^(\d+):(\d+)(?::(\d+))?$/.exec(h || "");
  return m ? (+m[1]) * 3600 + (+m[2]) * 60 + (+(m[3] || 0)) : null;
}
function detailVers(objet) {          /* "vol=TU701 retard_min=25" -> {vol: "TU701", ...} */
  const o = {};
  for (const m of (objet || "").matchAll(/(\w+)=(\S+(?: \S+)*?)(?= \w+=|$)/g)) o[m[1]] = m[2];
  return o;
}
async function api(url, options) {
  const r = await fetch(url, options);
  const j = await r.json();
  if (!r.ok) throw new Error(j.erreur || r.statusText);
  return j;
}

/* ------------------------------------------------------------------ */
/* Plan de l'aeroport                                                  */
/* ------------------------------------------------------------------ */
const POSITIONS = {
  G10: [80, 70], G11: [195, 70], G12: [310, 70], G15: [455, 70], G18: [600, 70],
  H: [430, 215], S1: [610, 300],
  G20: [790, 200], G22: [800, 330], G24: [925, 380],
};
const TACHES = {   /* priorite, deadline, type : pour les explications */
  T0: "T0 (sporadique, priorité 85, D = 20 ms)", T5: "T5 (sporadique, priorité 80, D = 50 ms)",
  T1: "T1 (périodique, priorité 75, P = D = 100 ms)", T4: "T4 (pool de 3 threads, priorité 74, D = 100 ms)",
  T8: "T8 (sporadique, priorité 70, D = 250 ms)", T2: "T2 (périodique, priorité 55, P = D = 500 ms)",
  T6: "T6 (pool de 4 threads, bande IA, D = 300 ms)", T7: "T7 (bande IA, D = 500 ms)",
};

function positionsAeroport(aero) {
  const pos = { ...POSITIONS };
  const noms = new Set();
  aero.aretes.forEach(([a, b]) => { noms.add(a); noms.add(b); });
  aero.portes.forEach((p) => noms.add(p.porte));
  aero.vols.forEach((v) => { noms.add(v.porte); noms.add(v.porte_depart); });
  const inconnus = [...noms].filter((n) => n && !pos[n]).sort();
  inconnus.forEach((n, i) => { pos[n] = [60 + (i % 13) * 72, i < 13 ? 405 : 160]; });
  return pos;
}

/* ------------------------------------------------------------------ */
/* Etat de l'aeroport, reconstruit en appliquant les etapes une a une  */
/* ------------------------------------------------------------------ */
function etatInitial(ex) {
  const a = ex.aeroport;
  const etat = { portes: {}, vols: {}, zones: {}, groupes: {}, heure: null, bus_libres: 5, decision: null };
  a.portes.forEach((p) => { etat.portes[p.porte] = { etat: p.etat === "hs" ? "hs" : p.etat, vol: p.vol || "" }; });
  a.vols.forEach((v) => {
    etat.vols[v.vol] = { ...v, retard: 0, estimee: v.arrivee_prevue, porte_actuelle: v.porte, risque: null,
                         source: null, bande: null, marge: null, prioritaire: null, touche: false };
  });
  a.zones.forEach((z) => {
    etat.zones[z.zone] = { personnes: +z.personnes, debit: +z.debit_par_min, attente: +z.personnes / +z.debit_par_min };
  });
  const occupes = (ex.scenario.bus_occupes || "").split(",").filter(Boolean).length;
  etat.bus_libres = 5 - occupes;
  return etat;
}

/* Chaque regle reconnait une ligne de journal et rend une etape : titre, explication,
   notion du cours, messages a animer, effet sur l'etat. */
function construireEtapes(ex) {
  const etapes = [];
  const lignes = ex.lignes;
  const decisions = ex.decisions.slice();
  const debut = lignes.filter((l) => l.t < -0.001);
  const reparti = ex.processus === "reparti";

  etapes.push({
    i: debut.length - 1, t: null, noeuds: ["A", "B", "C", "D"], tache: "",
    titre: "Démarrage du système",
    texte: `<p>${reparti ? "Quatre processus" : "Deux processus"} démarrent : <b>B</b>, l'IA en Python (forêt aléatoire, port 5001),
      et ${reparti ? "<b>A</b>, <b>C</b>, <b>D</b> en trois processus C/POSIX reliés par TCP" : "<b>A</b>, <b>C</b>, <b>D</b> dans un seul processus C/POSIX"}.
      Tous les threads tournent en <b>${ex.temps_reel ? "SCHED_FIFO" : "SCHED_OTHER"}</b>, épinglés sur le cœur 0.</p>
      <p>Situation de départ : ${ex.aeroport.vols.map((v) => `<b>${esc(v.vol)}</b> attendu à ${esc(v.arrivee_prevue)} porte ${esc(v.porte)}`).join(", ")}.
      ${ex.aeroport.zones.map((z) => `File de sécurité ${esc(z.zone)} : ${esc(z.personnes)} personnes.`).join(" ")}</p>`,
    notion: ex.temps_reel
      ? "<b>SCHED_FIFO</b> : priorités fixes, le plus prioritaire s'exécute toujours. Un seul cœur : l'ordre est celui des priorités, pas du parallélisme."
      : "Pas root : les threads tournent en SCHED_OTHER. Tout fonctionne, mais les mesures ne sont pas temps réel (lancer avec sudo).",
    fleches: [], effet: () => {},
  });

  const ajouter = (l, idx, e) => {
    const v = /\b(TU\d+)\b/.exec(e.titre || "");
    etapes.push({ i: idx, t: l.t, sc: l.sc, noeuds: [l.noeud], tache: l.tache, vol: v ? v[1] : null, ...e });
  };
  const enAttente = new Map();      /* groupes qui attendent un bus, et leur priorite */

  lignes.forEach((l, idx) => {
    if (l.t < -0.001) return;
    const x = l.texte;
    let m;

    if (l.noeud === "SIM" && (m = /^envoie (evt-\d+) (\S+)/.exec(x))) {
      const e = ex.entrees[m[1]] || { detail: "" };
      const d = detailVers(e.detail);
      let quoi = "";
      if (m[2] === "FLIGHT_DELAY") quoi = `<b>${esc(d.vol)}</b> annonce <span class="chiffre retard">${esc(d.retard_min)} min de retard</span> (${esc(d.passagers || "?")} passagers, dont <b>${esc(d.correspondances || "?")} en correspondance</b>).`;
      else if (m[2] === "GATE_DOWN") quoi = `La porte <b>${esc(d.porte)}</b> tombe en panne${d.cause ? ` (${esc(d.cause)})` : ""}.`;
      else if (m[2] === "QUEUE_LEVEL") quoi = `La file de sécurité <b>${esc(d.zone)}</b> monte à <b>${esc(d.personnes)} personnes</b>.`;
      else if (m[2] === "GATE_RELEASE") quoi = `La porte <b>${esc(d.porte)}</b> est libérée.`;
      ajouter(l, idx, {
        noeuds: ["SIM"], titre: `Événement : ${m[2]}`,
        texte: `<p>${quoi}</p><p>Le simulateur envoie le message <code>${esc(m[2])}</code> au nœud A, sur TCP, en une ligne JSON horodatée (CLOCK_MONOTONIC).</p>`,
        notion: "Le <b>simulateur</b> rejoue le scénario en temps accéléré (1 min d'aéroport = 1 s réelle), à des dates absolues : pas de dérive.",
        fleches: [["SIM", "A", m[2]]], effet: () => {},
      });
      return;
    }
    if (l.tache === "T0" && (m = /^recu (evt-\d+) (\S+) \(transit ([\d.]+) ms\)\s*(.*)$/.exec(x))) {
      const d = detailVers(m[4]);
      let suite = "", fl = [], effet = () => {};
      if (m[2] === "FLIGHT_DELAY") {
        suite = `Il met à jour la <b>table des vols</b> (A en est le seul propriétaire) et prévient C par un message <code>EVENT</code>.`;
        fl = [["A", "C", "EVENT retard"]];
        effet = (s) => {
          const v = s.vols[d.vol];
          if (v) { v.retard = +d.retard_min; v.estimee = hms(sec(v.arrivee_prevue) + 60 * v.retard); v.touche = true; }
        };
      } else if (m[2] === "GATE_DOWN") {
        suite = `Il confie la panne à <b>T5</b>, la tâche d'alerte (file non bloquante).`;
      } else if (m[2] === "QUEUE_LEVEL") {
        suite = `Il transmet la mesure au nœud D, qui gère les files de sécurité.`;
        fl = [["A", "D", "QUEUE_LEVEL"]];
      } else if (m[2] === "GATE_RELEASE") {
        suite = `Il rend la porte au moniteur des portes.`;
      }
      ajouter(l, idx, {
        titre: `A reçoit ${m[2]}`,
        texte: `<p><b>${TACHES.T0}</b> lit le message, le valide et l'aiguille. Temps de transit mesuré : <span class="chiffre">${fmt(m[3], 3)} ms</span>.</p><p>${suite}</p>`,
        notion: "<b>Tâche sporadique</b> : T0 se réveille à chaque événement, au plus une fois par Tmin = 20 ms. C'est la deadline la plus courte, donc la priorité la plus haute (Deadline Monotonic).",
        fleches: fl, effet,
      });
      return;
    }
    if (l.tache === "T5" && (m = /^ALERTE (\S+) hors service/.exec(x))) {
      ajouter(l, idx, {
        titre: `Alerte : ${m[1]} hors service`,
        texte: `<p><b>${TACHES.T5}</b> retire <b>${esc(m[1])}</b> des portes attribuables, dans le <b>moniteur des portes</b>.</p>`,
        notion: "<b>Deadline Monotonic</b> : T5 a D = 50 ms pour Tmin = 200 ms. Avec RM (par période), elle passerait derrière T1, T4 et T8 ; avec DM elle passe juste après T0.",
        fleches: [], effet: (s) => { s.portes[m[1]] = { etat: "hs", vol: "" }; s.change = m[1]; },
      });
      return;
    }
    if (l.tache === "T5" && (m = /^(\S+) perd sa porte (\S+)/.exec(x))) {
      ajouter(l, idx, {
        titre: `${m[1]} perd sa porte ${m[2]}`,
        texte: `<p>Le vol <b>${esc(m[1])}</b> occupait <b>${esc(m[2])}</b> : il n'a plus de porte. A prévient C (<code>EVENT porte_hs</code>) pour qu'il décide d'une réaffectation.</p>`,
        notion: "A est le <b>seul propriétaire</b> des portes : C ne les modifie jamais, il les demande.",
        fleches: [["A", "C", "EVENT porte_hs"]],
        effet: (s) => { const v = s.vols[m[1]]; if (v) { v.porte_actuelle = ""; v.touche = true; } },
      });
      return;
    }
    if (l.tache === "T4" && (m = /porte (\S+) reservee pour (\S+) \(la plus proche de (\S+)\)/.exec(x))) {
      ajouter(l, idx, {
        titre: `Porte ${m[1]} réservée pour ${m[2]}`,
        texte: `<p>C a demandé une porte (<code>GATE_REQ</code>). Un thread de <b>${TACHES.T4}</b> entre dans le moniteur et réserve <b>${esc(m[1])}</b>, la porte libre la plus proche de <b>${esc(m[3])}</b> (la porte du vol suivant), puis répond <code>GATE_ACK</code>.</p>`,
        notion: "<b>Moniteur des portes</b> : un sémaphore compte les portes libres, un mutex à héritage de priorité protège l'état. « Choisir une porte libre » et « la marquer réservée » forment une seule section critique : aucune double réservation (0 sur 1000 essais, contre 7 sans verrou).",
        fleches: [["C", "A", "GATE_REQ"], ["A", "C", "GATE_ACK " + m[1]]],
        effet: (s) => {
          for (const [n, p] of Object.entries(s.portes)) if (p.vol === m[2] && p.etat === "reservee") s.portes[n] = { etat: "libre", vol: "" };
          s.portes[m[1]] = { etat: "reservee", vol: m[2] };
          const v = s.vols[m[2]]; if (v) { v.porte_actuelle = m[1]; v.touche = true; }
          s.change = m[1];
        },
      });
      return;
    }
    if (l.tache === "T4" && (m = /aucune porte libre pour (\S+)/.exec(x))) {
      ajouter(l, idx, {
        titre: `Aucune porte libre pour ${m[1]}`,
        texte: `<p>Le moniteur n'a trouvé aucune porte libre à temps (attente bornée à 60 ms pour un vol prioritaire). A répond un refus.</p>`,
        notion: "<b>Attente bornée</b> : une tâche temps réel n'attend jamais indéfiniment une ressource.",
        fleches: [["C", "A", "GATE_REQ"], ["A", "C", "refus"]], effet: () => {},
      });
      return;
    }
    if (l.tache === "T0" && (m = /^porte (\S+) liberee/.exec(x))) {
      ajouter(l, idx, {
        titre: `Porte ${m[1]} libérée`, texte: `<p>Le vol est parti : <b>${esc(m[1])}</b> redevient attribuable.</p>`,
        notion: "Libérer une porte fait un <b>V</b> sur le sémaphore des portes libres : un thread en attente peut la prendre.",
        fleches: [], effet: (s) => { s.portes[m[1]] = { etat: "libre", vol: "" }; s.change = m[1]; },
      });
      return;
    }
    if (l.tache === "T2" && (m = /^zone (\S+) : (\d+) personnes, attente ([\d.]+) min publiee/.exec(x))) {
      const z = ex.aeroport.zones.find((q) => q.zone === m[1]);
      ajouter(l, idx, {
        titre: `Sécurité ${m[1]} : ${m[2]} personnes`,
        texte: `<p><b>${TACHES.T2}</b> recalcule l'attente : ${esc(m[2])} personnes ÷ ${esc(z ? z.debit_par_min : "?")} par minute = <span class="chiffre">${fmt(m[3], 0)} min</span>, et la publie pour C.</p>
          <p>La mesure n'est prise en compte qu'à la période suivante de T2 : la décision liée à la file arrive donc environ 400 ms après l'événement (budget de 750 ms = période de T2 + deadline de T8).</p>`,
        notion: "<b>Tâche périodique</b> : T2 se réveille toutes les 500 ms à une date absolue (clock_nanosleep, TIMER_ABSTIME). Elle échantillonne la file au lieu de réagir à chaque mesure.",
        fleches: [], effet: (s) => { s.zones[m[1]] = { ...(s.zones[m[1]] || {}), personnes: +m[2], attente: +m[3] }; },
      });
      return;
    }
    if (l.tache === "T8" && (m = /^DECISION (\S+) \(([^)]+)\) : porte (\S+), risque (\S+) \[([^\]]+)\], (\S+), bande IA (\d+), T8 ([\d.]+) ms, bout en bout ([\d.]+) ms/.exec(x))) {
      const d = decisions.find((q) => q.vol === m[1] && Math.abs(q.t - l.t) < 1) || {};
      const ia = m[5] === "IA";
      const risque = parseFloat(m[4]);
      const budget = d.budget || (m[2] === "file" ? 750 : 400);
      const total = d.depuis_injection ?? +m[9];
      const calcul = ia ? `30 + 19 × ${fmt(risque, 3)} = <b>${m[7]}</b>` : `<b>${m[7]}</b> (ordre fixe : risque inconnu)`;
      ajouter(l, idx, {
        titre: `Décision pour ${m[1]} (${m[2] === "porte_hs" ? "porte en panne" : m[2]})`,
        texte: `<p><b>${TACHES.T8}</b> décide :</p>
          <p>· Porte : <b>${esc(m[3])}</b><br>
          · Risque de rater la correspondance : ${ia ? `<span class="chiffre">${fmt(risque, 3)}</span> (IA, seuil 0,30)` : `<span class="source-repli">${esc(m[5])}</span>`} → <b>${m[6] === "PRIORITAIRE" ? "groupe prioritaire" : "groupe normal"}</b><br>
          · Priorité du groupe dans la bande IA : ${calcul}${d.marge_min != null ? `<br>· Marge de correspondance : <b>${fmt(d.marge_min, 0)} min</b>` : ""}</p>
          <p>Temps de T8 : <span class="chiffre">${fmt(m[8], 1)} ms</span> (D = 250 ms) · événement → décision : <span class="chiffre">${fmt(total, 1)} ms</span> (budget ${budget} ms).</p>`,
        notion: ia
          ? "<b>L'IA conseille</b> : C l'attend au plus 200 ms (sem_clockwait sur CLOCK_MONOTONIC). Son risque ne change que la priorité du groupe dans la bande 30–49 : les tâches critiques gardent leurs priorités DM."
          : "<b>Règle de repli</b> : l'IA n'a pas répondu dans les 200 ms. C décide seul avec une règle déterministe (plus de 20 passagers en correspondance et marge < 40 min → prioritaire). La deadline est tenue sans l'IA.",
        fleches: ia ? [["C", "B", "PREDICT_REQ"], ["B", "C", "RISK " + fmt(risque, 2)], ["C", "D", "GROUP_REQ"]]
                    : [["C", "B", "PREDICT_REQ", "repli"], ["C", "D", "GROUP_REQ"]],
        decision: d,
        effet: (s) => {
          const v = s.vols[m[1]];
          if (v) Object.assign(v, { risque: ia ? risque : null, source: m[5], bande: +m[7], prioritaire: m[6] === "PRIORITAIRE",
                                    marge: d.marge_min ?? v.marge, touche: true });
          s.decision = d;
        },
      });
      return;
    }
    if (l.tache === "T6" && (m = /^(\S+) : ([\w>]+), (\d+) m, ([\d.]+) min de marche \+ ([\d.]+) min de securite, bande IA (\d+)(, demande un bus)?/.exec(x))) {
      const chemin = m[2].split(">");
      ajouter(l, idx, {
        titre: `Chemin du groupe ${m[1]}`,
        texte: `<p><b>${TACHES.T6}</b> calcule le plus court chemin : <b>${chemin.join(" → ")}</b>, <span class="chiffre">${m[3]} m</span>, soit ${fmt(m[4], 1)} min de marche + ${fmt(m[5], 0)} min de sécurité.</p>
          <p>Le thread prend la priorité du groupe (<b>${m[6]}</b>).${m[7] ? " Plus de 400 m : le groupe <b>demande un bus</b>." : ""}</p>`,
        notion: "<b>Bande IA (30–49)</b> : le seul endroit où l'IA réordonne. Le thread prend la priorité du groupe (pthread_setschedprio) : le groupe le plus à risque calcule et obtient un bus le premier. Chemin : algorithme de Dijkstra sur le graphe des portes.",
        fleches: [], effet: (s) => {
          s.groupes[m[1]] = { ...(s.groupes[m[1]] || {}), chemin, distance: +m[3], bande: +m[6], transport: m[7] ? "demande un bus" : "à pied" };
        },
      });
      return;
    }
    if (l.tache === "T6" && (m = /^(\S+) attend un bus \(bande (\d+)\), dernier bus utile a (\S+)/.exec(x))) {
      enAttente.set(m[1], +m[2]);
      ajouter(l, idx, {
        titre: `${m[1]} attend un bus`,
        texte: `<p>Le groupe attend un bus sur le <b>sémaphore des bus</b>, au plus jusqu'à ${esc(m[3])} (après, un bus ne servirait plus à rien).</p>`,
        notion: "<b>Sémaphore compteur</b> (5 bus). Quand un bus se libère (sem_post), le noyau réveille le thread en attente <b>le plus prioritaire</b>, donc le groupe le plus à risque ; à priorité égale, le premier arrivé.",
        fleches: [], effet: (s) => { s.groupes[m[1]] = { ...(s.groupes[m[1]] || {}), transport: "attend un bus" }; },
      });
      return;
    }
    if (l.tache === "T6" && (m = /^(\S+) : bus (\S+) obtenu a (\S+) apres ([\d.]+) min d'attente/.exec(x))) {
      const moi = enAttente.get(m[1]);
      enAttente.delete(m[1]);
      const autres = [...enAttente.entries()];
      const choix = autres.length
        ? `<p>${autres.map(([v, b]) => `<b>${esc(v)}</b> (priorité ${b})`).join(", ")} attend${autres.length > 1 ? "ent" : ""} aussi.
           Le noyau a réveillé <b>${esc(m[1])}</b>${moi != null ? ` (priorité ${moi})` : ""} : ${autres.some(([, b]) => b < (moi ?? 0)) ? "le plus prioritaire, donc le plus à risque selon l'IA" : "premier arrivé à priorité égale"}.</p>`
        : "";
      ajouter(l, idx, {
        titre: `${m[1]} obtient le bus ${m[2]}`,
        texte: `<p>Bus <b>${esc(m[2])}</b> obtenu à ${esc(m[3])}, après ${fmt(m[4], 1)} min d'attente.</p>${choix}`,
        notion: autres.length
          ? "<b>Réveil par priorité</b> : sur un sémaphore POSIX, le thread en attente le plus prioritaire (SCHED_FIFO) passe en premier. En ordre fixe (tous à 40), ce serait le premier arrivé : l'IA change qui attrape sa correspondance."
          : "Opération <b>P</b> sur le sémaphore des bus : jamais plus de 5 groupes transportés à la fois.",
        fleches: [], effet: (s) => { s.groupes[m[1]] = { ...(s.groupes[m[1]] || {}), transport: `bus ${m[2]}` }; s.bus_libres -= 1; },
      });
      return;
    }
    if (l.tache === "T6" && (m = /^(\S+) : aucun bus avant (\S+), le groupe marchera/.exec(x))) {
      enAttente.delete(m[1]);
      ajouter(l, idx, {
        titre: `Pas de bus pour ${m[1]}`,
        texte: `<p>Aucun bus ne s'est libéré avant ${esc(m[2])} : le groupe marchera.</p>`,
        notion: "<b>Attente bornée</b> : l'attente d'un bus s'arrête à la dernière heure où il serait utile.",
        fleches: [], effet: (s) => { s.groupes[m[1]] = { ...(s.groupes[m[1]] || {}), transport: "à pied (pas de bus)" }; },
      });
      return;
    }
    if (l.tache === "T2" && (m = /^bus (\S+) libere/.exec(x))) {
      ajouter(l, idx, {
        titre: `Bus ${m[1]} de nouveau libre`, texte: `<p>T2 rend le bus <b>${esc(m[1])}</b> (opération <b>V</b>).</p>`,
        notion: "Le <b>V</b> réveille le groupe en attente le plus prioritaire : c'est ici que l'ordre guidé par l'IA fait la différence.",
        fleches: [], effet: (s) => { s.bus_libres += 1; },
      });
      return;
    }
    if (l.tache === "T7" && (m = /^NOTIFICATION (\S+)( \[PRIORITAIRE\])? : (.*): correspondance (tenue|MANQUEE)/.exec(x))) {
      const suite = lignes.slice(idx + 1, idx + 4).find((q) => q.tache === "T7" && q.texte.startsWith(m[1] + " : notification"));
      const ms = suite ? /([\d.]+) ms/.exec(suite.texte) : null;
      const tenue = m[4] === "tenue";
      ajouter(l, idx, {
        titre: `Les passagers de ${m[1]} sont prévenus`,
        texte: `<p><b>${TACHES.T7}</b> envoie au groupe :</p><p style="font-style:italic">« ${esc(m[3].trim())} »</p>
          <p>Correspondance : <span class="${tenue ? "etat-ok" : "etat-ko"}">${tenue ? "tenue ✓" : "MANQUÉE ✗"}</span>${ms ? ` · événement → notification : <span class="chiffre">${fmt(ms[1], 1)} ms</span>` : ""}</p>`,
        notion: "Fin de la chaîne : <b>événement → T0 → T8 (porte, IA) → T6 → T7</b>, en quelques millisecondes, sous les deadlines.",
        fleches: [], effet: (s) => { s.groupes[m[1]] = { ...(s.groupes[m[1]] || {}), statut: tenue ? "tenue" : "manquée" }; },
      });
      return;
    }
    if (/DEPASSEMENT/.test(x)) {
      ajouter(l, idx, {
        titre: "Deadline dépassée", texte: `<p class="etat-ko">${esc(x)}</p>`,
        notion: "Un dépassement est compté quand le temps de réponse R dépasse la deadline D.", fleches: [], effet: () => {},
      });
      return;
    }
    if (l.tache === "T8" && /repli|aucune porte obtenue/.test(x) && !/^DECISION/.test(x)) {
      ajouter(l, idx, { titre: "C : délai dépassé", texte: `<p>${esc(x)}</p>`, notion: "", fleches: [], effet: () => {} });
    }
  });

  const fin = lignes.length - 1;
  etapes.push({ i: fin, t: lignes.length ? lignes[fin].t : 0, noeuds: [], tache: "", titre: "Bilan", fin: true,
                texte: bilanHtml(ex), notion: "", fleches: [], effet: () => {} });
  return etapes;
}

function bilanHtml(ex) {
  const dep = ex.taches.reduce((s, t) => s + (parseInt(t["Dépassements"], 10) || 0), 0);
  const tenues = ex.decisions.filter((d) => d.tenu).length;
  const c = ex.resume.correspondances;
  const max = ex.decisions.reduce((s, d) => Math.max(s, d.depuis_injection ?? d.e2e), 0);
  return `<p>· <b>${tenues} / ${ex.decisions.length}</b> décisions dans leur budget (la plus lente : ${fmt(max, 1)} ms)<br>
    · <b class="${dep ? "etat-ko" : "etat-ok"}">${dep} deadline manquée</b> sur toutes les tâches de tous les nœuds<br>
    ${c ? `· <b>${c[0]} / ${c[1]}</b> passagers en correspondance tiennent leur vol<br>` : ""}
    ${ex.resume.portes ? `· Portes à la fin : ${esc(ex.resume.portes[0])}<br>` : ""}
    · Codes de sortie : ${esc(ex.codes || "—")} (0 = aucune deadline manquée)</p>
    <p>Voir l'onglet <b>Tâches et deadlines</b> : temps de réponse mesuré de chaque tâche face à sa deadline.</p>`;
}

/* ------------------------------------------------------------------ */
/* Dessins                                                             */
/* ------------------------------------------------------------------ */
function dessinerCarte(ex, etat, etape) {
  const svg = $("#carte");
  svg.innerHTML = "";
  const pos = positionsAeroport(ex.aeroport);
  const departs = {};
  ex.aeroport.vols.forEach((v) => { (departs[v.porte_depart] ||= []).push(`${v.vol_suivant} ${v.depart_suivant}`); });

  const defs = el("defs", {}, svg);
  const motif = el("pattern", { id: "hachures", width: 8, height: 8, patternUnits: "userSpaceOnUse", patternTransform: "rotate(45)" }, defs);
  el("rect", { width: 8, height: 8, fill: "#fbe9eb" }, motif);
  el("rect", { width: 3, height: 8, fill: "#f2c1c7" }, motif);

  /* voies de circulation : bande claire et axe pointillé, comme sur une carte d'aérodrome */
  const g = el("g", {}, svg);
  const aretes = ex.aeroport.aretes.filter(([a, b]) => pos[a] && pos[b]);
  aretes.forEach(([a, b]) => el("line", { x1: pos[a][0], y1: pos[a][1], x2: pos[b][0], y2: pos[b][1], class: "voie" }, g));
  aretes.forEach(([a, b]) => el("line", { x1: pos[a][0], y1: pos[a][1], x2: pos[b][0], y2: pos[b][1], class: "voie-axe" }, g));

  /* chemins des groupes : celui de l'etape courante en avant, les autres estompes */
  const focus = etape && etape.vol;
  const groupes = Object.entries(etat.groupes).filter(([, gr]) => gr.chemin);
  const traces = groupes.slice().sort(([a], [b]) => (a === focus) - (b === focus));
  traces.forEach(([vol, gr]) => {
    const pts = gr.chemin.filter((n) => pos[n]).map((n) => pos[n].join(",")).join(" ");
    const estompe = focus && vol !== focus ? " estompe" : "";
    el("polyline", { points: pts, class: `chemin-gaine${estompe}` }, svg);
    el("polyline", { points: pts, class: `chemin${estompe}` }, svg);
  });
  /* distances par-dessus les chemins, pour rester lisibles */
  aretes.forEach(([a, b, d]) => {
    texteSvg(svg, (pos[a][0] + pos[b][0]) / 2 + 8, (pos[a][1] + pos[b][1]) / 2 - 8, `${d} m`, "arete-texte");
  });
  groupes.forEach(([vol, gr], k) => {
    const eg = el("g", { class: `etiquette-chemin${focus && vol !== focus ? " estompe" : ""}` }, svg);
    const txt = `${vol} ${gr.transport || ""}${gr.statut ? ", correspondance " + gr.statut : ""}`;
    const r = el("rect", { x: 14, y: 318 + k * 28 - 16, height: 23, rx: 3 }, eg);
    const t = texteSvg(eg, 24, 318 + k * 28, txt, "");
    r.setAttribute("width", (t.getComputedTextLength() || txt.length * 6.6) + 20);
  });

  for (const n of Object.keys(pos)) {
    const [x, y] = pos[n];
    if (n === "H" || /^H\d*$/.test(n)) {
      const c = el("g", { class: "carrefour" }, svg);
      el("circle", { cx: x, cy: y, r: 17 }, c); texteSvg(c, x, y + 5, n, "");
      continue;
    }
    if (etat.zones[n] || /^S\d+$/.test(n)) {
      const z = etat.zones[n] || { personnes: 0, attente: 0 };
      const s = el("g", { class: "securite" }, svg);
      el("rect", { x: x - 74, y: y - 38, width: 148, height: 78, rx: 4, class: "fond" }, s);
      el("rect", { x: x - 73, y: y - 37, width: 146, height: 23, rx: 3, class: "plaque" }, s);
      texteSvg(s, x, y - 20, `Sécurité ${n}`, "nom");
      texteSvg(s, x, y + 7, `${z.personnes} personnes, ${fmt(z.attente, 0)} min`, "info");
      el("rect", { x: x - 58, y: y + 18, width: 116, height: 8, rx: 2, class: "jauge-fond" }, s);
      el("rect", { x: x - 58, y: y + 18, width: Math.min(116, z.personnes / 200 * 116), height: 8, rx: 2, class: "jauge" }, s);
      continue;
    }
    const p = etat.portes[n];
    let cls = "depart", info = (departs[n] || []).join(", ") || "";
    if (p) { cls = p.etat === "hs" ? "hs" : p.etat; info = p.etat === "hs" ? "hors service" : (p.vol || "libre"); }
    else if (!departs[n] && !/^G/.test(n)) continue;
    const pg = el("g", { class: `porte ${cls}${etat.change === n ? " change" : ""}` }, svg);
    el("rect", { x: x - 48, y: y - 27, width: 96, height: 56, rx: 4, class: "corps" }, pg);
    el("rect", { x: x - 47, y: y - 26, width: 94, height: 22, rx: 3, class: "plaque" }, pg);
    texteSvg(pg, x, y - 10, n, "nom");
    texteSvg(pg, x, y + 18, info.length > 16 ? info.slice(0, 15) + "…" : info, "info");
  }
}

const NOEUDS_FLUX = {
  SIM: { x: 45, y: 125, role: "simulateur" }, A: { x: 178, y: 125, role: "vols, portes" },
  C: { x: 362, y: 125, role: "décision" }, B: { x: 508, y: 40, role: "IA (Python)" },
  D: { x: 508, y: 210, role: "passagers" },
};
const DEMI_L = 38, DEMI_H = 25;
const LIENS = [["SIM", "A"], ["A", "C"], ["C", "A"], ["C", "B"], ["B", "C"], ["C", "D"], ["A", "D"]];

function geometrie(a, b) {
  const p = NOEUDS_FLUX[a], q = NOEUDS_FLUX[b];
  const dx = q.x - p.x, dy = q.y - p.y, L = Math.hypot(dx, dy);
  const ux = dx / L, uy = dy / L, nx = -uy, ny = ux;                /* normale : aller et retour separes */
  const bord = (u, v) => Math.min(DEMI_L / Math.max(Math.abs(u), 1e-6), DEMI_H / Math.max(Math.abs(v), 1e-6)) + 3;
  const r = bord(ux, uy);
  return { p, q, ux, uy, nx, ny, x1: p.x + ux * r + nx * 7, y1: p.y + uy * r + ny * 7,
           x2: q.x - ux * r + nx * 7, y2: q.y - uy * r + ny * 7 };
}
function cheminFleche(a, b) {
  const g = geometrie(a, b);
  if (a === "A" && b === "D") return `M ${g.p.x + 8} ${g.p.y + DEMI_H + 2} Q ${g.p.x + 30} ${g.q.y} ${g.q.x - DEMI_L - 3} ${g.q.y + 6}`;
  return `M ${g.x1} ${g.y1} L ${g.x2} ${g.y2}`;
}
function positionEtiquette(a, b) {
  const g = geometrie(a, b);
  if (a === "A" && b === "D") return [g.p.x + 92, g.q.y + 22];
  const mx = (g.x1 + g.x2) / 2, my = (g.y1 + g.y2) / 2;
  return [mx + g.nx * 15, my + g.ny * 15 + 4];
}

function dessinerFlux(etape) {
  const svg = $("#flux");
  svg.innerHTML = "";
  const defs = el("defs", {}, svg);
  const css = getComputedStyle(document.documentElement);
  const teinte = (v) => css.getPropertyValue(v).trim();
  for (const [n, couleur] of [["gris", "#cbd3d8"], ["A", teinte("--A")], ["B", teinte("--B")], ["C", teinte("--C")], ["D", teinte("--D")], ["SIM", teinte("--SIM")], ["rouge", teinte("--ko")]]) {
    const m = el("marker", { id: `pointe-${n}`, viewBox: "0 0 10 10", refX: 9, refY: 5, markerWidth: 7, markerHeight: 7, orient: "auto-start-reverse" }, defs);
    el("path", { d: "M 0 0 L 10 5 L 0 10 z", fill: couleur }, m);
  }
  const actives = new Map((etape?.fleches || []).map((f, k) => [`${f[0]}>${f[1]}`, { f, k }]));
  for (const [a, b] of LIENS) {
    const act = actives.get(`${a}>${b}`);
    const repli = act && act.f[3] === "repli";
    const couleur = repli ? "rouge" : a;
    const attrs = { d: cheminFleche(a, b), class: `fleche${act ? " active" : ""}${repli ? " repli" : ""}`,
                    "marker-end": `url(#pointe-${act ? couleur : "gris"})` };
    if (act && !repli) attrs.style = `stroke: var(--${a})`;
    el("path", attrs, svg);
  }
  const actifs = new Set((etape?.noeuds || []).concat((etape?.fleches || []).flatMap((f) => [f[0], f[1]])));
  for (const [n, p] of Object.entries(NOEUDS_FLUX)) {
    const g = el("g", { class: `noeud${actifs.has(n) ? " actif" : ""}` }, svg);
    el("rect", { x: p.x - DEMI_L, y: p.y - DEMI_H, width: 2 * DEMI_L, height: 2 * DEMI_H, stroke: `var(--${n})` }, g);
    const t = texteSvg(g, p.x, p.y + 1, n === "SIM" ? "SIM" : n, "lettre"); t.setAttribute("fill", `var(--${n})`);
    texteSvg(g, p.x, p.y + 16, p.role, "role");
  }
  /* messages : etiquette et point qui parcourt la fleche, l'un apres l'autre */
  (etape?.fleches || []).forEach(([a, b, nom, mode], k) => {
    const d = cheminFleche(a, b);
    const [lx, ly] = positionEtiquette(a, b);
    const t = texteSvg(svg, lx, ly, mode === "repli" ? "pas de réponse (200 ms)" : nom, "msg-texte");
    t.setAttribute("fill", mode === "repli" ? "var(--ko)" : `var(--${a})`);
    const point = el("circle", { r: 6, fill: mode === "repli" ? "var(--ko)" : `var(--${a})`, stroke: "#fff", "stroke-width": 2, opacity: 0 }, svg);
    const anim = el("animateMotion", { dur: "0.9s", begin: `${0.15 + k * 0.7}s`, fill: "freeze", path: d }, point);
    el("set", { attributeName: "opacity", to: 1, begin: `${0.15 + k * 0.7}s` }, point);
    void anim;
  });
}

function dessinerVols(etat) {
  const zone = $("#vols");
  const vols = Object.values(etat.vols).sort((a, b) => (b.touche - a.touche) || a.arrivee_prevue.localeCompare(b.arrivee_prevue));
  zone.innerHTML = vols.map((v) => {
    const g = etat.groupes[v.vol] || {};
    const risque = v.risque;
    return `<div class="vol${v.touche ? " touche" : ""}">
      <div class="ligne1"><span class="code">${esc(v.vol)}</span>
        ${v.prioritaire === null ? "" : v.prioritaire ? '<span class="drapeau prioritaire">groupe prioritaire</span>' : '<span class="drapeau normal">groupe normal</span>'}</div>
      <div class="grille-vol">
        <span>Arrivée</span><span>${esc(v.arrivee_prevue)}${v.retard ? ` → <b>${esc(v.estimee)}</b> <span class="retard">+${v.retard} min</span>` : ""}</span>
        <span>Porte</span><span>${v.porte_actuelle ? `<b>${esc(v.porte_actuelle)}</b>` : '<span class="etat-ko">aucune</span>'}${v.porte_actuelle !== v.porte ? ` <span class="petit">(prévue ${esc(v.porte)})</span>` : ""}</span>
        <span>Correspondance</span><span>${esc(v.correspondances)} passagers → ${esc(v.vol_suivant)} à ${esc(v.depart_suivant)}, porte ${esc(v.porte_depart)}</span>
        ${v.marge != null ? `<span>Marge</span><span><b>${fmt(v.marge, 0)} min</b></span>` : ""}
        ${g.transport ? `<span>Groupe</span><span>${esc(g.transport)}${g.statut ? `, <span class="${g.statut === "tenue" ? "etat-ok" : "etat-ko"}">correspondance ${g.statut}</span>` : ""}</span>` : ""}
      </div>
      ${v.source ? `<div class="risque"><span>Risque</span>
        <div class="rail"><div class="valeur" style="width:${risque == null ? 0 : risque * 100}%"></div><div class="seuil" style="left:30%" title="seuil 0,30"></div></div>
        <b>${risque == null ? `<span class="source-repli">repli</span>` : fmt(risque, 2)}</b><span class="petit">priorité ${v.bande}</span></div>` : ""}
    </div>`;
  }).join("");
}

function barre(val, max) {
  const r = Math.max(0, Math.min(1, val / max));
  const cls = val > max ? "ko" : r > 0.6 ? "haut" : "";
  return `<div class="barre-budget" title="${fmt(val, 1)} / ${max} ms"><i class="${cls}" style="width:${Math.max(r * 100, 1.5)}%"></i></div>`;
}

function dessinerDecisions(ex, tCourant) {
  if (!ex.decisions.length) { $("#decisions").innerHTML = '<p class="vide">Aucune décision dans cette exécution.</p>'; return; }
  const lignes = ex.decisions.map((d) => {
    const total = d.depuis_injection ?? d.e2e;
    const futur = tCourant === null || d.t > tCourant + 0.001;
    return `<tr class="${futur ? "futur" : ""}">
      <td>${esc(d.sc)}</td><td><b>${esc(d.vol)}</b><br><span class="petit">${esc(d.type)}</span></td>
      <td>${esc(d.porte)}</td>
      <td class="n">${d.source === "IA" ? fmt(d.risque, 3) : "—"}<br><span class="${d.source === "IA" ? "source-ia" : "source-repli"}">${d.source === "IA" ? "IA" : "repli"}</span></td>
      <td class="n"><b>${fmt(total, 1)}</b> ms <span class="petit">/ ${d.budget}</span>${barre(total, d.budget)}</td>
      <td>${d.tenu ? '<span class="etat-ok">✓</span>' : '<span class="etat-ko">✗</span>'}</td></tr>`;
  }).join("");
  $("#decisions").innerHTML = `<table><thead><tr><th>Heure</th><th>Vol</th><th>Porte</th><th class="n">Risque</th>
    <th class="n" title="De l'événement à la décision, face au budget">Délai (ms)</th><th>Tenu</th></tr></thead><tbody>${lignes}</tbody></table>`;
}

function dessinerChronologie(ex, etapes, k) {
  const iMax = etapes[k] ? etapes[k].i : -1;
  const iCourant = etapes[k] && k > 0 ? etapes[k].i : -2;
  const html = ex.lignes.map((l, idx) => {
    const cls = idx > iMax ? "futur" : idx === iCourant ? "courant" : "";
    return `<tr class="cliquable ${cls}" data-i="${idx}"><td class="n">${l.t < 0 ? "démarrage" : fmt(l.t, 1)}</td><td>${esc(l.sc)}</td>
      <td><span class="badge-noeud ${esc(l.noeud)}">${esc(l.noeud)}</span></td><td>${esc(l.tache)}</td><td>${esc(l.texte)}</td></tr>`;
  }).join("");
  $("#chronologie").innerHTML = `<table><thead><tr><th class="n">t (ms)</th><th>Heure</th><th>Nœud</th><th>Tâche</th><th>Journal</th></tr></thead><tbody>${html}</tbody></table>
    <p class="note-tableau">Journaux des nœuds fusionnés sur CLOCK_MONOTONIC (commune à tous les processus). t = 0 : envoi du premier événement. Cliquer une ligne pour aller à l'étape correspondante.</p>`;
  const cour = $("#chronologie tr.courant"), boite = $("#chronologie");
  if (cour) boite.scrollTop = Math.max(0, cour.offsetTop - boite.clientHeight / 2);   /* sans faire defiler la page */
}

function dessinerTaches(ex) {
  if (!ex.taches.length) { $("#taches").innerHTML = '<p class="vide">Pas de bilan des tâches : le nœud n\'a pas écrit son résumé.</p>'; return; }
  const ordre = (t) => -(parseInt(t["Prio"], 10) || 0);
  const rows = ex.taches.slice().sort((a, b) => ordre(a) - ordre(b)).map((t) => {
    const r = parseFloat(t["R max (ms)"]), d = parseFloat(t["D (ms)"]);
    const dep = parseInt(t["Dépassements"], 10) || 0;
    return `<tr><td><b>${esc(t["Tâche"])}</b></td><td><span class="badge-noeud ${esc(t["Nœud"])}">${esc(t["Nœud"])}</span></td>
      <td>${esc(t["Rôle"])}</td><td>${esc(t["Type"])}</td><td class="n">${esc(t["Prio"])}</td>
      <td class="n">${esc(t["P ou Tmin (ms)"])}</td><td class="n"><b>${esc(t["D (ms)"])}</b></td><td class="n">${esc(t["Activations"])}</td>
      <td class="n">${esc(t["C max mesuré (ms)"])}</td><td class="n"><b>${esc(t["R max (ms)"])}</b></td>
      <td>${isNaN(r) ? "—" : barre(r, d)}</td><td class="n">${isNaN(r) ? "—" : fmt(100 * r / d, 1) + " %"}</td>
      <td class="n ${dep ? "etat-ko" : "etat-ok"}">${dep}</td></tr>`;
  }).join("");
  $("#taches").innerHTML = `<table><thead><tr><th>Tâche</th><th>Nœud</th><th>Rôle</th><th>Type</th><th class="n">Prio</th>
    <th class="n">P ou Tmin</th><th class="n">D (ms)</th><th class="n">Activations</th><th class="n">C max (ms)</th>
    <th class="n">R max (ms)</th><th>R max face à D</th><th class="n">R / D</th><th class="n">Dépassements</th></tr></thead><tbody>${rows}</tbody></table>
    <p class="note-tableau">C = temps CPU d'un job (CLOCK_THREAD_CPUTIME_ID) ; R = temps de réponse, de la libération à la fin du job
    (CLOCK_MONOTONIC, préemptions comprises). Un dépassement est compté quand R &gt; D. Priorités : bande haute par Deadline Monotonic,
    bande IA 30–49 (T6, T7 : 40 au repos, la priorité du groupe pendant le traitement), T9 en bande basse.</p>`;
}

function dessinerGroupes(ex) {
  const g = ex.groupes;
  if (!g.length) { $("#groupes").innerHTML = '<p class="vide">Aucun groupe de passagers dans cette exécution.</p>'; return; }
  const cols = ["Vol", "Passagers", "Risque", "Bande IA", "Transport", "Rang bus", "Bus obtenu", "Groupe prêt",
                "Arrivée porte de départ", "Fermeture", "Correspondance"];
  $("#groupes").innerHTML = `<table><thead><tr>${cols.map((c) => `<th>${c}</th>`).join("")}</tr></thead><tbody>
    ${g.map((r) => `<tr>${cols.map((c) => `<td class="${c === "Correspondance" ? (r[c] === "tenue" ? "etat-ok" : "etat-ko") : ""}">${esc(r[c] ?? "—")}</td>`).join("")}</tr>`).join("")}
    </tbody></table>
    <p class="note-tableau">${ex.resume.correspondances ? `Correspondances tenues : <b>${ex.resume.correspondances[0]} / ${ex.resume.correspondances[1]}</b> passagers. ` : ""}${ex.resume.bus ? `Bus libres à la fin : ${ex.resume.bus[0]} / ${ex.resume.bus[1]}.` : ""}</p>`;
}

/* ------------------------------------------------------------------ */
/* Lecteur                                                             */
/* ------------------------------------------------------------------ */
const L = { ex: null, etapes: [], k: 0, minuterie: null };

function etatA(k) {
  const s = etatInitial(L.ex);
  for (let j = 0; j <= k; j++) { s.change = null; L.etapes[j].effet(s); }
  return s;
}

function afficher(k) {
  if (!L.ex) return;
  L.k = Math.max(0, Math.min(k, L.etapes.length - 1));
  const e = L.etapes[L.k];
  const s = etatA(L.k);
  const ligne = L.ex.lignes[e.i];
  $("#num-etape").textContent = L.k;
  $("#nb-etapes").textContent = L.etapes.length - 1;
  $("#titre-etape").textContent = e.titre;
  $("#texte-etape").innerHTML = e.texte;
  $("#notion-etape").innerHTML = e.notion ? `<span class="titre-notion">Notion du cours</span>${e.notion}` : "";
  $("#qui-etape").innerHTML = (e.noeuds || []).map((n) => `<span class="etiq ${n}">${n === "SIM" ? "Simulateur" : "Nœud " + n}</span>`).join("")
    + (e.tache && /^T\d/.test(e.tache) ? `<span class="etiq tache">${e.tache}</span>` : "");
  $("#temps-etape").textContent = e.t === null || e.t === undefined ? "" : `t = ${fmt(e.t, 1)} ms`;
  $("#heure").textContent = e.sc && e.sc !== "--:--:--" ? e.sc : (ligne && ligne.sc !== "--:--:--" ? ligne.sc : (L.ex.scenario.debut || "--:--:--"));
  document.querySelectorAll("#frise button").forEach((b, j) => {
    b.classList.toggle("fait", j < L.k);
    b.classList.toggle("courant", j === L.k);
  });
  dessinerCarte(L.ex, s, e);
  dessinerFlux(e);
  dessinerVols(s);
  dessinerDecisions(L.ex, e.fin ? Infinity : (e.t ?? null));
  dessinerChronologie(L.ex, L.etapes, L.k);
  $("#btn-prec").disabled = $("#btn-debut").disabled = L.k === 0;
  $("#btn-suiv").disabled = $("#btn-fin").disabled = L.k === L.etapes.length - 1;
  if (L.k === L.etapes.length - 1) arreterLecture();
}

function lecture() {
  if (L.minuterie) return arreterLecture();
  if (L.k >= L.etapes.length - 1) afficher(0);
  $("#btn-lecture").textContent = "⏸ Pause";
  const pas = () => {
    afficher(L.k + 1);
    if (L.k < L.etapes.length - 1) L.minuterie = setTimeout(pas, +$("#vitesse").value);
    else arreterLecture();
  };
  L.minuterie = setTimeout(pas, 300);
}
function arreterLecture() {
  clearTimeout(L.minuterie); L.minuterie = null;
  $("#btn-lecture").textContent = "▶ Lecture";
}

function charger(ex) {
  arreterLecture();
  document.body.classList.remove("sans-execution");
  L.ex = ex;
  L.etapes = construireEtapes(ex);
  $("#nom-scenario").textContent = ex.scenario.nom;
  $("#description-scenario").textContent = ex.scenario.description || "";
  const rt = $("#badge-rt"); rt.textContent = ex.temps_reel ? "SCHED_FIFO sur le cœur 0" : "SCHED_OTHER (sans root)"; rt.className = `pastille ${ex.temps_reel ? "ok" : "alerte"}`;
  $("#badge-proc").textContent = ex.processus === "reparti" ? "A, C, D : 3 processus (TCP)" : "A, C, D : 1 processus";
  const ia = $("#badge-ia"); ia.textContent = ex.ia_coupee ? "IA coupée, règle de repli" : "IA active"; ia.className = `pastille ${ex.ia_coupee ? "alerte" : "ok"}`;
  const dep = ex.taches.reduce((s, t) => s + (parseInt(t["Dépassements"], 10) || 0), 0);
  const tenues = ex.decisions.filter((d) => d.tenu).length;
  $("#verdict").innerHTML = `<span class="${tenues === ex.decisions.length ? "ok" : "ko"}">${tenues} / ${ex.decisions.length} décisions dans le budget</span><span class="${dep ? "ko" : "ok"}">${dep} deadline manquée</span>`;
  $("#console").textContent = [...(ex.entete || []), "", ...(ex.ia || [])].join("\n");
  dessinerTaches(ex);
  dessinerGroupes(ex);
  $("#frise").innerHTML = L.etapes.map((e, j) => {
    const cls = j === 0 || e.fin ? "fin" : (e.noeuds && e.noeuds[0]) || "SIM";
    return `<button type="button" tabindex="-1" class="${esc(cls)}" data-k="${j}" title="Étape ${j} : ${esc(e.titre)}" aria-label="Étape ${j} : ${esc(e.titre)}"></button>`;
  }).join("");
  afficher(0);
}

/* ------------------------------------------------------------------ */
/* Lancement en direct                                                 */
/* ------------------------------------------------------------------ */
function signaler(titre, detail) {
  $("#titre-etape").textContent = titre;
  $("#texte-etape").innerHTML = `<p>${detail}</p>`;
  $("#notion-etape").innerHTML = "";
}

function ligneDirect(src, texte) {
  const z = $("#direct-lignes");
  const d = document.createElement("div");
  d.innerHTML = `<span class="src ${esc(src)}">${esc(src === "all" ? "A·C·D" : src.toUpperCase())}</span> ${esc(texte)}`;
  z.appendChild(d);
  z.scrollTop = z.scrollHeight;
}

async function lancer() {
  const nom = $("#choix-scenario").value;
  $("#btn-lancer").disabled = true;
  try {
    await api("/api/lancer", { method: "POST", headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ scenario: nom, ia_coupee: $("#opt-ia-coupee").checked, un_processus: $("#opt-un").checked }) });
  } catch (e) {
    signaler("La démo n'a pas pu démarrer", `${esc(e.message)}. Vérifier que le serveur tourne (<code>sudo make ui</code>) et qu'aucune autre démo n'est en cours.`);
    $("#btn-lancer").disabled = false;
    return;
  }
  $("#direct-lignes").innerHTML = "";
  $("#direct-etat").textContent = "Démarrage des nœuds…";
  $("#voile").hidden = false;
  const console_ = [];
  const source = new EventSource("/api/flux?depuis=0");
  source.onmessage = async (msg) => {
    const e = JSON.parse(msg.data);
    if (e.type === "console") { console_.push(e.texte); ligneDirect("console", e.texte); }
    if (e.type === "journal") {
      ligneDirect(e.fichier, (e.sc ? `[${e.sc}] ` : "") + (e.tache ? e.tache + "  " : "") + e.texte);
      if (e.fichier === "injecteur") $("#direct-etat").textContent = "Le simulateur rejoue le scénario…";
    }
    if (e.type === "fin") {
      source.close();
      $("#direct-etat").textContent = "Terminé, préparation du rejeu…";
      try {
        const ex = await api(`/api/execution?dossier=${encodeURIComponent(e.dossier)}`);
        ex.entete = [...console_, "", ...(ex.entete || [])];
        charger(ex);
        await remplirExecutions();
        $("#choix-execution").value = e.dossier;
      } catch (err) {
        signaler("Exécution illisible", `${esc(err.message)}. Les journaux sont dans <code>${esc(e.dossier)}</code>.`);
      }
      $("#voile").hidden = true;
      $("#btn-lancer").disabled = false;
    }
  };
  source.onerror = () => { $("#direct-etat").textContent = "Connexion au serveur perdue, nouvelle tentative…"; };
}

async function remplirExecutions() {
  const liste = await api("/api/executions");
  const sel = $("#choix-execution");
  sel.innerHTML = '<option value="">Choisir…</option>' +
    liste.map((x) => `<option value="${esc(x.dossier)}">${esc(x.scenario)}, le ${esc(x.date)} (${esc(x.dossier.replace("results/", ""))})</option>`).join("");
  return liste;
}

/* ------------------------------------------------------------------ */
/* Demarrage                                                           */
/* ------------------------------------------------------------------ */
function brancher() {
  $("#btn-suiv").onclick = () => { arreterLecture(); afficher(L.k + 1); };
  $("#btn-prec").onclick = () => { arreterLecture(); afficher(L.k - 1); };
  $("#btn-debut").onclick = () => { arreterLecture(); afficher(0); };
  $("#btn-fin").onclick = () => { arreterLecture(); afficher(L.etapes.length - 1); };
  $("#btn-lecture").onclick = lecture;
  document.addEventListener("keydown", (e) => {
    if (e.target.matches("select, input") || !L.ex) return;
    if (e.key === "ArrowRight") { arreterLecture(); afficher(L.k + 1); e.preventDefault(); }
    if (e.key === "ArrowLeft") { arreterLecture(); afficher(L.k - 1); e.preventDefault(); }
    if (e.key === " " && !e.target.matches("button")) { lecture(); e.preventDefault(); }
    if (e.key === "Home") { arreterLecture(); afficher(0); e.preventDefault(); }
    if (e.key === "End") { arreterLecture(); afficher(L.etapes.length - 1); e.preventDefault(); }
  });
  $("#frise").addEventListener("click", (e) => {
    const b = e.target.closest("button[data-k]");
    if (b) { arreterLecture(); afficher(+b.dataset.k); }
  });
  document.querySelectorAll(".onglet").forEach((b) => b.onclick = () => {
    document.querySelectorAll(".onglet").forEach((x) => { x.classList.toggle("actif", x === b); x.setAttribute("aria-selected", x === b); });
    document.querySelectorAll(".panneau").forEach((p) => p.classList.toggle("actif", p.id === "onglet-" + b.dataset.onglet));
  });
  $("#chronologie").addEventListener("click", (e) => {
    const tr = e.target.closest("tr[data-i]");
    if (!tr || !L.ex) return;
    const i = +tr.dataset.i;
    let k = 0;
    L.etapes.forEach((s, j) => { if (s.i <= i && !s.fin) k = j; });
    arreterLecture(); afficher(k);
  });
}

async function demarrer() {
  brancher();
  document.body.classList.add("sans-execution");
  ["#btn-prec", "#btn-suiv", "#btn-debut", "#btn-fin"].forEach((s) => { $(s).disabled = true; });
  if (EXPORT) {
    $("#commandes").innerHTML = '<span class="pastille">Exécution enregistrée : ' + esc(EXPORT.dossier) + "</span>";
    charger(EXPORT);
    return;
  }
  try {
    const [scs, etat] = await Promise.all([api("/api/scenarios"), api("/api/etat")]);
    $("#choix-scenario").innerHTML = scs.map((s) => `<option value="${esc(s.nom)}" title="${esc(s.description)}">${esc(s.nom)}</option>`).join("");
    if (!etat.root) {
      const b = $("#badge-rt"); b.textContent = "Serveur sans root : démo en SCHED_OTHER"; b.className = "pastille alerte";
    }
    $("#choix-scenario").onchange = async () => {
      const s = await api(`/api/scenario?nom=${encodeURIComponent($("#choix-scenario").value)}`);
      $("#nom-scenario").textContent = s.nom;
      $("#description-scenario").textContent = s.description;
      $("#opt-ia-coupee").checked = s.nom === "ia_coupee";
    };
    $("#choix-scenario").onchange();
    $("#btn-lancer").onclick = lancer;
    $("#choix-execution").onchange = async (e) => {
      if (!e.target.value) return;
      charger(await api(`/api/execution?dossier=${encodeURIComponent(e.target.value)}`));
    };
    const liste = await remplirExecutions();
    /* ecran utile des l'ouverture : la derniere execution du scenario choisi */
    const derniere = liste.find((x) => x.scenario === $("#choix-scenario").value) || liste[0];
    if (derniere) {
      $("#choix-execution").value = derniere.dossier;
      charger(await api(`/api/execution?dossier=${encodeURIComponent(derniere.dossier)}`));
    }
  } catch (e) {
    $("#titre-etape").textContent = "Serveur injoignable";
    $("#texte-etape").innerHTML = `<p>Lancer le serveur sous WSL avec <code>sudo make ui</code>, puis recharger cette page.</p><p>Sans WSL, ouvrir <code>ui/demo.html</code> : c'est le rejeu d'une démo enregistrée.</p><p class="petit">${esc(e.message)}</p>`;
  }
}

demarrer();
