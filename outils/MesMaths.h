/*
 * MesMaths.h
 *
 *  Created on: 22 oct. 2025
 *      Author: Dom
 */

#ifndef OUTILS_MESMATHS_H_
#define OUTILS_MESMATHS_H_

#include <cstdlib>
#include <cmath>

using namespace std;

class MesMaths
{
public:

    static constexpr float PI = 3.14159265;
    static constexpr float DEUXPI = 2*PI;
    inline static const float racineDEUXPI = sqrt(DEUXPI);
    //resolutionSysteme22

    /**
     *
     * crée un nombre pseudo-aléatoire dans l'intervalle [0,1]
     *
     * il faut d'abord faire un appel à srand()
     *
     * */
    static double random()
    {
        int x = rand();

        return x/(double)RAND_MAX;

    }

    /**
     * TACHE : perturbe aléatoirement la valeur de x
     * choisir EPS tel que 0 <= EPS.
     * renvoie une valeur v telle que x-EPS*x <= v <= x+EPS*x
     *
     *  il faut d'abord faire un appel à srand()
     * */
    static double perturbe(const double & x, const double & EPS = 0.05)
    {
        double e  = random();			// 0 <= e <= 1
        // -1 <= 2*e-1 <= 1
        double p = EPS*(2*e-1);			// -EPS <= p <= EPS
        return (p+1)*x;
    }

    /** on suppose que xMin <= xMax à l'appel
     * met à jour l'intervalle [xMin,xMax] grâce à a */
    static void englobant(const double & a, double & xMin, double & xMax)
    {
        if (a < xMin) xMin = a;
        else
            if (xMax < a) xMax = a;
    }


    /**
     * retourne une valeur qui suit la loi de proba de Gauss centrée réduite
     *
     * algo de Box-Muller
     *
     * */
/*
    static double randomGaussv0()
    {
        double y1 = random();
        double y2 = random();
        double r = cos(DEUXPI*y1);
        double u = log(racineDEUXPI*y2);
        double t = sqrt(-2*u);

        return r*t;
    }

    static double randomGauss()
    {
        int t1[] = {-1,1};
        int y1 = rand();
        double y2 = random();
        double r = t1[y1%2];
        double u = log(racineDEUXPI*y2);
        double t = sqrt(-2*u);

        return r*t;
    }
*/

};



#endif /* OUTILS_MESMATHS_H_ */
