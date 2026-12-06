#include "jet.h"

Jet buildJet(Engine *e, Airframe *a, Gun *g, MissleLauncher* ms, Wings *w){
    Jet jet = {*e, *a, *g, *ms, *w};
    return jet;
}