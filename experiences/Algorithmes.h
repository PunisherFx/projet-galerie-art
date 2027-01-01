/*
 * Algorithmes.h
 *
 * Design pattern fabrique : cree tous les algorithmes a comparer, ranges par nom
 */

#ifndef ALGORITHMES_H
#define ALGORITHMES_H

#include <map>
#include <memory>
#include <string>
#include <ArrondiPL.h>
#include <GloutonCouplage.h>
#include <GloutonDegreMax.h>
#include <PrimalDual.h>

template <class S, class T>
map<string, shared_ptr<AlgoCouverture<S,T>>> creeAlgorithmes()
{
    return {{"degre", make_shared<GloutonDegreMax<S,T>>()},
            {"couplage", make_shared<GloutonCouplage<S,T>>()},
            {"arrondiPL", make_shared<ArrondiPL<S,T>>()},
            {"primalDual", make_shared<PrimalDual<S,T>>()}};
}

#endif //ALGORITHMES_H
