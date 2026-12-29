#!/usr/bin/env bash
# CI-06 e CI-09C. Dalla radice del progetto, bash tests/qa_verifica.sh.
# Debian, Bash, compilatore C++20, CMake, Ninja, Python 3 e, senza la copia locale,
# libsdl3-dev e pkg-config. CINTEL_SYSTEM_SDL=ON forza SDL3 di sistema.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p qa/{build,prove/ci09c,esiti}
unset PYTHONOPTIMIZE
if [[ ${CINTEL_SYSTEM_SDL:-OFF} != ON && $(uname -sm) == 'Linux x86_64' &&
      -f dipendenze/SDL3/lib/libSDL3.so.0 && -f dipendenze/SDL3/include/SDL3/SDL.h ]]; then
    sistema=OFF
    include=(-Idipendenze/SDL3/include)
    librerie=(qa/build/libSDL3.so.0 '-Wl,-rpath,$ORIGIN/build')
    echo 'QA con SDL3 locale'
else
    sistema=ON
    if ! command -v pkg-config >/dev/null || ! versione=$(pkg-config --modversion sdl3); then
        echo 'Servono SDL3 con file di sviluppo e pkg-config. Su Debian usare libsdl3-dev e pkg-config.' >&2
        exit 1
    fi
    # Il programma e il test usano la libreria dinamica. Le dipendenze private
    # di SDL3 per un collegamento statico non fanno parte di questa prova.
    include=("-I$(pkg-config --variable=includedir sdl3)")
    librerie=("-L$(pkg-config --variable=libdir sdl3)" -lSDL3)
    echo "QA con SDL3 di sistema $versione"
fi
cmake -S . -B qa/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCINTEL_SYSTEM_SDL="$sistema"
cmake --build qa/build --parallel 4
ctest --test-dir qa/build --output-on-failure | tee qa/esiti/ctest.txt
cmake --install qa/build --prefix "$PWD/qa/rilascio" >qa/prove/install.log
for prova in indipendente reti; do
    "${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -DCINTEL_AUDIO -Isim -Isrc "${include[@]}" \
        "tests/qa_${prova}.cpp" qa/build/CMakeFiles/cintel.dir/src/{ui,panels,sound}.cpp.o \
        qa/build/libmodello.a "${librerie[@]}" -o "qa/${prova}"
done
# CI-14C. Un archivio della v0.2.0 è facoltativo e resta fuori dai sorgenti.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_percorsi.cpp qa/build/libmodello.a -o qa/percorsi
qa/percorsi ${QA_SAO4:+"$QA_SAO4"} | tee qa/esiti/percorsi.txt
# CI-15C. L'eventuale directory QA_SAO5 contiene le tre partite di riferimento del ciclo 6.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_nuclei.cpp qa/build/libmodello.a -o qa/nuclei
qa/nuclei ${QA_SAO5:+"$QA_SAO5"} | tee qa/esiti/nuclei.txt
# CI-17C. La tabella indipendente è il riferimento per i due CSV localizzati.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_separazioni.cpp qa/build/libmodello.a -o qa/separazioni
qa/separazioni | tee qa/esiti/separazioni.txt
# CI-19C. Le misure usano le posizioni osservate a ogni chiusura.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_unita.cpp qa/build/libmodello.a -o qa/unita
qa/unita | tee qa/esiti/unita.txt
# CI-20C. Le due serie di misure sono già uscite da qa/unita.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_presidi.cpp qa/build/libmodello.a -o qa/presidi
qa/presidi | tee qa/esiti/presidi.txt
# CI-21C. Osservazione giornaliera dei servizi e delle presenze reali.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_continuita.cpp qa/build/libmodello.a -o qa/continuita
qa/continuita | tee qa/esiti/continuita.txt
# CI-22C. Il campione riservato è distinto dalle prove di sviluppo.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_campione.cpp qa/build/libmodello.a -o qa/campione
qa/campione qa/esiti/campione | tee qa/esiti/campione.txt
# CI-24C. Frequenze quotidiane per fonte e previsioni individuali.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_ascolto.cpp qa/build/libmodello.a -o qa/ascolto
qa/ascolto qa/prove/ci24c | tee qa/esiti/ascolto.txt
cp qa/prove/ci24c/ascolto.csv qa/esiti/ascolto.csv
# CI-25C. Memorie ricostruite sulle posizioni della sera precedente.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_provenienza.cpp qa/build/libmodello.a -o qa/provenienza
qa/provenienza | tee qa/esiti/provenienza.txt
# CI-27C. Il campione delle notizie usa due scenari accoppiati per seme.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_notizie.cpp qa/build/libmodello.a -o qa/notizie
qa/notizie qa/prove/ci27c | tee qa/esiti/notizie.txt
cp qa/prove/ci27c/notizie.csv qa/esiti/notizie.csv
# CI-29C. Ogni anteprima è confrontata con il giorno effettivamente trascorso.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_giornata.cpp qa/build/libmodello.a -o qa/giornata
qa/giornata qa/prove/ci29c | tee qa/esiti/giornata.txt
# CI-30C. Controllo giornaliero degli scambi mediante copia a trasferimenti disattivati.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_mutuo.cpp qa/build/libmodello.a -o qa/mutuo
qa/mutuo qa/prove/ci30c | tee qa/esiti/mutuo.txt
cp qa/prove/ci30c/mutuo.csv qa/esiti/mutuo.csv
# CI-31C. Verifica delle richieste su stati chiusi e con ordini reali.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_richieste.cpp qa/build/libmodello.a -o qa/richieste
qa/richieste qa/prove/ci31c | tee qa/esiti/richieste.txt
# CI-32C. I due programmi usano lo stesso modello ma registri distinti.
# Si conserva il CSV della prova solo se le 64 righe coincidono byte per byte.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_solidarieta.cpp qa/build/libmodello.a -o qa/solidarieta
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/sim_solidarieta.cpp qa/build/libmodello.a -o qa/sim_solidarieta
qa/solidarieta qa/prove/ci32c/qa | tee qa/esiti/solidarieta.txt
qa/sim_solidarieta qa/prove/ci32c/modello | tee -a qa/esiti/solidarieta.txt
cmp qa/prove/ci32c/qa/solidarieta.csv qa/prove/ci32c/modello/solidarieta.csv
cp qa/prove/ci32c/qa/solidarieta.csv qa/esiti/solidarieta.csv
echo "Mutuo aiuto, confronto indipendente di 32 coppie superato." | tee -a qa/esiti/solidarieta.txt
# CI-34C. Lavoro locale ricalcolato dalle attività di ciascuna persona.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_lavoro.cpp qa/build/libmodello.a -o qa/lavoro
qa/lavoro qa/prove/ci34c | tee qa/esiti/lavoro.txt
# CI-35C. Confronto con il percorso ordinario per ciascun giorno.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_turni.cpp qa/build/libmodello.a -o qa/turni
qa/turni qa/prove/ci35c | tee qa/esiti/turni.txt
cp qa/prove/ci35c/turni.csv qa/esiti/turni.csv
# CI-36C. Soccorsi alternativi riprodotti sui due distretti del turno.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_confronto.cpp qa/build/libmodello.a -o qa/confronto
qa/confronto qa/prove/ci36c | tee qa/esiti/confronto.txt
# CI-37C. Registri indipendenti delle persone e dei distretti.
# Entrambi i CSV completi restano disponibili per eventuali verifiche.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_assistenza.cpp qa/build/libmodello.a -o qa/assistenza
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/sim_assistenza.cpp qa/build/libmodello.a -o qa/sim_assistenza
qa/assistenza qa/prove/ci37c/qa | tee qa/esiti/assistenza.txt
qa/sim_assistenza qa/prove/ci37c/modello | tee -a qa/esiti/assistenza.txt
cmp qa/prove/ci37c/qa/assistenza.csv qa/prove/ci37c/modello/assistenza.csv
cp qa/prove/ci37c/qa/assistenza.csv qa/esiti/assistenza.csv
echo "Turni di assistenza, 32 coppie con conteggi indipendenti identici." | tee -a qa/esiti/assistenza.txt
# CI-39C. Decisione di governo contro avanzamenti reali e soglie mirate.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_governo.cpp qa/build/libmodello.a -o qa/governo
qa/governo qa/prove/ci39c | tee qa/esiti/governo.txt
# CI-40C. Passaggi ricostruiti da registrazioni estranee alla cronologia.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_passaggi.cpp qa/build/libmodello.a -o qa/passaggi
qa/passaggi qa/prove/ci40c | tee qa/esiti/passaggi.txt
# CI-41C. Previsioni locali confrontate con ordini e chiusure reali.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_risposta.cpp qa/build/libmodello.a -o qa/risposta
qa/risposta qa/prove/ci41c | tee qa/esiti/risposta.txt
# CI-42C. Prima si completano entrambi i registri separati. La copia
# comune segue soltanto dopo il riscontro integrale delle 96 alternative.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_mediazione.cpp qa/build/libmodello.a -o qa/mediazione
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/sim_mediazione.cpp qa/build/libmodello.a -o qa/sim_mediazione
qa/mediazione qa/prove/ci42c/qa > qa/esiti/mediazione.txt
qa/sim_mediazione qa/prove/ci42c/modello >> qa/esiti/mediazione.txt
cmp qa/prove/ci42c/qa/risposta.csv qa/prove/ci42c/modello/risposta.csv
cp qa/prove/ci42c/qa/risposta.csv qa/esiti/risposta.csv
echo "Mediazione, 96 alternative con conteggi indipendenti identici." | tee -a qa/esiti/mediazione.txt
# CI-45C. Ricostruzione delle offerte sulle chiusure prive di scambi.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_ospitalita.cpp qa/build/libmodello.a -o qa/ospitalita
qa/ospitalita qa/prove/ci45c | tee qa/esiti/ospitalita.txt
cp qa/prove/ci45c/ospitalita.csv qa/esiti/ospitalita.csv
# CI-46C. Verifica del gruppo iniziale nelle partite con e senza soccorsi.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_soccorsi.cpp qa/build/libmodello.a -o qa/soccorsi
qa/soccorsi qa/prove/ci46c | tee qa/esiti/soccorsi.txt
cp qa/prove/ci46c/soccorsi.csv qa/esiti/soccorsi.csv
# CI-47C. Campione riservato. Conservare separati i risultati di studio e sviluppo.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_ospiti.cpp qa/build/libmodello.a -o qa/ospiti
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/sim_ospiti.cpp qa/build/libmodello.a -o qa/sim_ospiti
qa/ospiti qa/prove/ci47c/qa
qa/sim_ospiti qa/prove/ci47c/modello
cmp qa/prove/ci47c/qa/soccorsi.csv qa/prove/ci47c/modello/soccorsi.csv
cmp qa/prove/ci47c/qa/isola.csv qa/prove/ci47c/modello/isola.csv
cp qa/prove/ci47c/qa/soccorsi.csv qa/esiti/ospiti.csv
cp qa/prove/ci47c/qa/isola.csv qa/esiti/ospiti-isola.csv
echo "Soccorsi agli sfollati, 64 alternative e 64 letture nazionali coincidenti." | tee qa/esiti/ospiti.txt
# CI-50C. Carico calcolato dalla storia dei soggiorni e verifica di SAO_12.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_carico.cpp qa/build/libmodello.a -o qa/carico
qa/carico qa/prove/ci50c | tee qa/esiti/carico.txt
cp qa/prove/ci50c/verifica.csv qa/esiti/carico.csv
# CI-52C. Campione riservato. Conservare separati i risultati di studio e sviluppo.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_sostegno.cpp qa/build/libmodello.a -o qa/sostegno
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/sim_sostegno.cpp qa/build/libmodello.a -o qa/sim_sostegno
qa/sostegno qa/prove/ci52c/qa
qa/sim_sostegno qa/prove/ci52c/modello
cmp qa/prove/ci52c/qa/sostegno.csv qa/prove/ci52c/modello/sostegno.csv
cmp qa/prove/ci52c/qa/isola.csv qa/prove/ci52c/modello/isola.csv
cp qa/prove/ci52c/qa/sostegno.csv qa/esiti/sostegno.csv
cp qa/prove/ci52c/qa/isola.csv qa/esiti/sostegno-isola.csv
echo "Sostegno ai nuclei, 64 alternative e 64 letture nazionali coincidenti." | tee qa/esiti/sostegno.txt
# CI-59C. Limiti della campagna dai soli valori osservati e controllo del laboratorio.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_fonti.cpp qa/build/libmodello.a -o qa/fonti
qa/fonti qa/prove/ci59c | tee qa/esiti/fonti.txt
cp qa/prove/ci59c/fonti.csv qa/esiti/fonti.csv
# CI-57C. Campione riservato. Conservare separati i risultati di studio e sviluppo.
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/qa_durata.cpp qa/build/libmodello.a -o qa/durata
"${CXX:-c++}" -std=c++20 -O2 -Wall -Wextra -Isim tests/sim_durata.cpp qa/build/libmodello.a -o qa/sim_durata
qa/durata qa/prove/ci57c/qa
qa/sim_durata qa/prove/ci57c/modello
cmp qa/prove/ci57c/qa/durata.csv qa/prove/ci57c/modello/durata.csv
cmp qa/prove/ci57c/qa/isola.csv qa/prove/ci57c/modello/isola.csv
cp qa/prove/ci57c/qa/durata.csv qa/esiti/durata.csv
cp qa/prove/ci57c/qa/isola.csv qa/esiti/durata-isola.csv
echo "Durata dei patti, 64 partite e 7680 chiusure coincidenti." | tee qa/esiti/durata.txt
export SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=dummy CINTEL_VOLUME=70
for lingua in it en; do
    galleria="qa/prove/ci31c/galleria-$lingua"
    # Una nuova cartella impedisce che una cattura precedente copra un errore.
    mkdir -p "$galleria"
    uscita=$(mktemp -d "$galleria/prova.XXXXXX")
    qa/rilascio/cintel --lang "$lingua" --scenario scenari/mutuo.cfg --data "qa/prove/ci31c/profilo-$lingua" --gallery "$uscita"
    test "$(find "$uscita" -name '*.bmp' | wc -l)" = 19
    test -s "$uscita/18-mutuo.bmp"
    test -s "$uscita/19-richieste.bmp"
    echo "Mutuo aiuto $lingua, 19 schermate verificate." | tee -a qa/esiti/richieste.txt
done
{
    qa/indipendente
    SDL_AUDIO_DRIVER=assenza_test qa/indipendente muto
    CINTEL_VOLUME=0 qa/indipendente muto
    qa/rilascio/cintel --data qa/prove/profilo --days 1 | grep '^Day 2'
} | tee qa/esiti/indipendente.txt
python3 tests/qa_impatto.py | tee qa/esiti/impatto.txt
python3 tests/qa_scenari.py | tee qa/esiti/controlli.txt
{
    qa/reti
    python3 tests/qa_reti.py
} | tee qa/esiti/reti.txt
