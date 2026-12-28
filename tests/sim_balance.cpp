#include "sim.hpp"
#include <iostream>
#include <cstdlib>
using namespace ci;
int main(int argc, char **argv) {
    int n = argc > 1 ? std::atoi(argv[1]) : 10;
    std::cout << "classe,politica,seme,sostegno,tensione,servizi,sfollati,patti,fiducia,transizioni,vittoria,"
                 "contratto\n";
    for (int k = 1; k <= 3; ++k)
        for (int p = 0; p < 4; ++p)
            for (int i = 0; i < n; ++i) {
                Config c;
                c.difficulty = k;
                c.seed += i;
                if (argc > 2)
                    c.crisis = std::atoi(argv[2]);
                World w(c);
                simulate(w, c.deadline - 1, Policy(p));
                auto s = w.stats();
                std::cout << k << ',' << p << ',' << c.seed << ',' << s.support << ',' << s.tension << ','
                          << s.services << ',' << s.displaced << ',' << s.pacts << ',' << w.trust << ','
                          << s.transitions << ',' << (w.outcome.starts_with("Mandato riuscito")) << ','
                          << w.trade << '\n';
            }
}
