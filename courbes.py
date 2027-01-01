# Lit resultats.csv et cree temps.png, rapport.png et tableau.csv
# Installation : pip install matplotlib

import csv
from collections import defaultdict
from statistics import mean, stdev

import matplotlib.pyplot as plt
from matplotlib.lines import Line2D

ALGOS = {  # nom dans le csv : (nom affiche, couleur, forme du point, style du trait)
    "degre": ("glouton degré max", "#257de0", "o", "-"),
    "couplage": ("glouton couplage", "#f47230", "s", "-"),
    "arrondiPL": ("arrondi PL", "#00b894", "^", "-"),
    "primalDual": ("primal-dual", "#6a4ce2", "D", "--"),  # pointilles : souvent confondu avec le couplage
}

with open("resultats.csv") as f:
    lignes = list(csv.DictReader(f))


def graphe(l):
    return l["contour"], l["k"], l["graine"]


# pour chaque graphe : l'optimum s'il est connu, sinon la meilleure borne inferieure
optimum, borne = {}, defaultdict(float)
for l in lignes:
    borne[graphe(l)] = max(borne[graphe(l)], float(l["borne"]))
    if l["algo"] == "optimum":
        optimum[graphe(l)] = int(l["taille"])

# on regroupe les 10 graines de chaque (contour, algorithme, k)
groupes = defaultdict(list)
for l in lignes:
    if l["algo"] in ALGOS:
        rapport = int(l["taille"]) / optimum.get(graphe(l), borne[graphe(l)])
        groupes[l["contour"], l["algo"], int(l["k"])].append(
            {"n": int(l["n"]), "temps": float(l["temps"]), "tempsPL": float(l["tempsPL"]),
             "rapport": rapport, "exact": graphe(l) in optimum})

resume = []
for (contour, algo, k), v in groupes.items():
    r = {"contour": contour, "algo": algo, "k": k, "graphes": len(v), "n": mean(x["n"] for x in v),
         "reference": "optimum" if all(x["exact"] for x in v) else "borne inferieure"}
    for c in ("temps", "tempsPL", "rapport"):
        r[c + " moyen"] = mean(x[c] for x in v)
        r[c + " ecart-type"] = stdev(x[c] for x in v)
    resume.append(r)
resume.sort(key=lambda r: (r["contour"], list(ALGOS).index(r["algo"]), r["n"]))

with open("tableau.csv", "w", newline="") as f:
    sortie = csv.DictWriter(f, resume[0].keys())
    sortie.writeheader()
    sortie.writerows(resume)

contours = sorted({r["contour"] for r in resume})


def trace(colonne, titre, nom_axe, fichier, log):
    figure, cases = plt.subplots(1, len(contours), figsize=(12, 4.2), sharey=True, squeeze=False)
    for case, contour in zip(cases[0], contours):
        for algo, (_, couleur, forme, trait) in ALGOS.items():
            points = [r for r in resume if r["contour"] == contour and r["algo"] == algo]
            case.errorbar([r["n"] for r in points], [r[colonne + " moyen"] for r in points],
                          yerr=[r[colonne + " ecart-type"] for r in points],
                          color=couleur, linestyle=trait, linewidth=2, capsize=3)
            for r in points:  # point vide = on ne connait qu'une borne inferieure de l'optimum
                plein = colonne != "rapport" or r["reference"] == "optimum"
                case.plot(r["n"], r[colonne + " moyen"], forme, color=couleur, markersize=7,
                          markerfacecolor=couleur if plein else "white")
        case.set_title("contour " + contour)
        case.set_xlabel("nombre de sommets n")
        case.set_xscale("log")
        if log:
            case.set_yscale("log")
        case.grid(True, color="#e5e5e5")
        case.set_axisbelow(True)
        case.spines[["top", "right"]].set_visible(False)
    cases[0][0].set_ylabel(nom_axe)
    legende = [Line2D([], [], color=c, marker=f, linestyle=t, linewidth=2, label=nom) for nom, c, f, t in ALGOS.values()]
    figure.legend(handles=legende, loc="lower center", ncol=len(ALGOS), frameon=False)
    figure.suptitle(titre)
    figure.tight_layout(rect=(0, 0.07, 1, 1))
    figure.savefig(fichier, dpi=200)


trace("temps", "Temps d'exécution (moyenne et écart-type)", "temps (s)", "temps.png", True)
trace("rapport", "Rapport d'approximation (point plein : optimum exact, point vide : majorant)",
      "|C| / OPT", "rapport.png", False)
print("termine : voir temps.png, rapport.png et tableau.csv")
