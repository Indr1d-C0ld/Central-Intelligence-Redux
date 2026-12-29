cmake_minimum_required(VERSION 3.20)
project(cintel LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(CINTEL_SYSTEM_SDL "Usa SDL3 installata sul sistema" OFF)
if(CINTEL_SYSTEM_SDL
   OR NOT (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
   OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/dipendenze/SDL3/lib/libSDL3.so.0"
   OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/dipendenze/SDL3/include/SDL3/SDL.h")
  find_package(SDL3 CONFIG REQUIRED)
else()
  add_library(SDL3::SDL3 SHARED IMPORTED)
  set_target_properties(SDL3::SDL3 PROPERTIES IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/dipendenze/SDL3/lib/libSDL3.so.0" INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/dipendenze/SDL3/include")
  configure_file(dipendenze/SDL3/lib/libSDL3.so.0 libSDL3.so.0 COPYONLY)
  set(CMAKE_BUILD_WITH_INSTALL_RPATH YES)
  set(CMAKE_INSTALL_RPATH "$ORIGIN")
  install(FILES dipendenze/SDL3/lib/libSDL3.so.0 DESTINATION .)
endif()
add_library(modello STATIC sim/sim.cpp sim/io.cpp)
target_include_directories(modello PUBLIC sim)
add_executable(cintel src/main.cpp src/ui.cpp src/panels.cpp)
target_link_libraries(cintel PRIVATE modello SDL3::SDL3)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(cintel PRIVATE -Wall -Wextra -Wpedantic)
endif()
add_custom_target(grafica ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/arte" "$<TARGET_FILE_DIR:cintel>/arte")
# La copia privata può già contenere il font bitmap. Il sorgente pubblico
# produce solo quel file nella build, senza rigenerare le altre risorse.
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/arte/tipi.bin")
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  set(glifi "${CMAKE_CURRENT_BINARY_DIR}/arte/tipi.bin")
  add_custom_command(OUTPUT "${glifi}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/caratteri.py" "${glifi}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tools/caratteri.py"
    COMMENT "DejaVu Sans Bold -> arte/tipi.bin"
    VERBATIM)
  add_custom_target(caratteri DEPENDS "${glifi}")
  add_dependencies(grafica caratteri)
  if(CMAKE_CONFIGURATION_TYPES OR CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    add_custom_command(TARGET grafica POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "${glifi}" "$<TARGET_FILE_DIR:cintel>/arte/tipi.bin")
  endif()
  install(FILES "${glifi}" DESTINATION arte)
endif()
add_dependencies(cintel grafica)
install(TARGETS cintel RUNTIME DESTINATION .)
# La documentazione offline usa gli stessi percorsi relativi del repository.
# Elenco chiuso per cartella e nome, senza copiare archivi locali, risultati
# delle prove, dipendenze di sviluppo o directory di lavoro.
install(FILES CMakeLists.txt README.md CHANGELOG.md LICENSE DESTINATION .)
install(FILES dipendenze/DEJAVU-COPYRIGHT dipendenze/SDL3/COPYRIGHT DESTINATION .)
install(FILES dipendenze/DEJAVU-COPYRIGHT DESTINATION dipendenze)
install(FILES dipendenze/SDL3/COPYRIGHT DESTINATION dipendenze/SDL3)
install(FILES arte/carta.idx arte/palette.rgb DESTINATION arte)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/arte/tipi.bin")
  install(FILES arte/tipi.bin DESTINATION arte)
endif()
foreach(i RANGE 0 25)
  install(FILES "arte/luogo${i}.idx" DESTINATION arte OPTIONAL)
endforeach()
foreach(i RANGE 0 2)
  install(FILES "arte/ritratto${i}.idx" "arte/vista${i}.idx" DESTINATION arte)
endforeach()
install(FILES scenari/bollettino.cfg scenari/carico.cfg scenari/ospitalita.cfg scenari/controllo.cfg scenari/crisi.cfg scenari/legami.cfg
              scenari/nuclei-controllo.cfg scenari/nuclei.cfg
              scenari/turni.cfg scenari/rinvio.cfg scenari/mutuo.cfg scenari/provenienza.cfg scenari/presidi.cfg scenari/ospedale.cfg scenari/sao.cfg DESTINATION scenari)
install(FILES docs/ESPERIMENTO.md DESTINATION docs OPTIONAL)
install(FILES docs/DURATA.md docs/SOSTEGNO.md docs/OSPITI.md docs/MEDIAZIONE.md docs/ASSISTENZA.md docs/SOLIDARIETA.md docs/NOTIZIE.md docs/AUDIO.md docs/AVVIO.md docs/DESIGN.md docs/GRAFICA.md
              docs/SIMULAZIONE.md docs/CARTA.png docs/VEDUTE.png DESTINATION docs)
foreach(lingua IT EN)
  install(FILES "docs/CONFRONTO-${lingua}.png" "docs/LEGAMI-${lingua}.png"
                "docs/TENSIONE-${lingua}.png" "docs/PERCORSI-${lingua}.png" DESTINATION docs)
  install(FILES "docs/SOSTEGNO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/CARICO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/RIENTRI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/SOCCORSI-OSPITI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/OSPITALITA-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/MOVIMENTI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/RISPOSTA-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/PASSAGGI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/BOLLETTINO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/FONTI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/DURATA-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/RINVIO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/CONSIGLI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/GOVERNO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/SOCCORSI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/TURNI-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/LAVORO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/RICHIESTE-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "docs/MUTUO-${lingua}.png" DESTINATION docs)
  install(FILES "docs/GIORNATA-${lingua}.png" "docs/TRACCIA-${lingua}.png" "docs/PROVENIENZA-${lingua}.png" "docs/ASCOLTO-${lingua}.png" "docs/LETTURA-${lingua}.png" "docs/CONTINUITA-${lingua}.png" "docs/PRESIDI-${lingua}.png" "docs/PREVISIONE-${lingua}.png" "docs/SEPARAZIONI-${lingua}.png" "docs/NUCLEO-${lingua}.png" DESTINATION docs OPTIONAL)
  install(FILES "manuali/edizione/Sao-Madrigal-${lingua}.pdf" DESTINATION manuali/edizione)
endforeach()
install(FILES manuali/edizione/it.txt manuali/edizione/en.txt
              manuali/edizione/AGGIORNAMENTO.md manuali/edizione/genera.py DESTINATION manuali/edizione)
install(FILES src/ui.hpp src/ui.cpp src/main.cpp src/panels.cpp src/pixel.hpp src/audio.hpp
              src/icone_legami.hpp src/simboli_carta.hpp DESTINATION src)
install(FILES src/sound.cpp src/sound.hpp DESTINATION src OPTIONAL)
install(FILES sim/sim.hpp sim/sim.cpp sim/io.cpp sim/luoghi.inc DESTINATION sim)
install(FILES tests/qa_fonti.cpp tests/sim_durata.cpp tests/qa_durata.cpp
              tests/sim_sostegno.cpp tests/qa_sostegno.cpp
              tests/qa_carico.cpp tests/sim_ospiti.cpp tests/qa_ospiti.cpp
              tests/sim_mediazione.cpp tests/qa_mediazione.cpp
              tests/sim_assistenza.cpp tests/qa_assistenza.cpp
              tests/sim_solidarieta.cpp tests/qa_solidarieta.cpp
              tests/qa_soccorsi.cpp tests/qa_ospitalita.cpp tests/qa_risposta.cpp tests/qa_passaggi.cpp tests/qa_governo.cpp tests/qa_confronto.cpp tests/qa_turni.cpp tests/qa_lavoro.cpp tests/qa_richieste.cpp tests/qa_mutuo.cpp tests/qa_giornata.cpp tests/sim_notizie.cpp tests/qa_notizie.cpp
              tests/qa_impatto.py tests/qa_indipendente.cpp tests/qa_percorsi.cpp tests/qa_nuclei.cpp
              tests/sim_presidi.cpp tests/qa_provenienza.cpp tests/qa_ascolto.cpp tests/qa_campione.cpp tests/qa_continuita.cpp tests/qa_presidi.cpp tests/qa_unita.cpp tests/qa_separazioni.cpp tests/qa_reti.cpp tests/qa_reti.py
              tests/qa_scenari.py tests/qa_verifica.sh tests/sim_balance.cpp tests/sim_balance_100.csv
              tests/sim_balance_45.csv tests/sim_balance_85.csv tests/sim_campagne.cpp tests/sim_campagne.py
              tests/sim_legami.cpp tests/sim_tests.cpp DESTINATION tests)
install(FILES tools/atlante.py tools/caratteri.py tools/vedute.py
              tools/verifica_simboli.py tools/verifica_vedute.py DESTINATION tools)
enable_testing()
add_executable(sim_tests tests/sim_tests.cpp)
target_link_libraries(sim_tests PRIVATE modello)
if(MSVC)
  target_compile_options(sim_tests PRIVATE /UNDEBUG)
else()
  target_compile_options(sim_tests PRIVATE -UNDEBUG)
endif()
add_test(NAME simulazione COMMAND sim_tests WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
add_executable(sim_legami tests/sim_legami.cpp)
target_link_libraries(sim_legami PRIVATE modello)
if(MSVC)
  target_compile_options(sim_legami PRIVATE /UNDEBUG)
else()
  target_compile_options(sim_legami PRIVATE -UNDEBUG)
endif()
add_test(NAME sim_legami COMMAND sim_legami WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
foreach(lang IN ITEMS it en)
  add_test(NAME interfaccia_${lang} COMMAND cintel --self-test --lang ${lang} --data "${CMAKE_CURRENT_BINARY_DIR}/prova-${lang}")
  set_tests_properties(interfaccia_${lang} PROPERTIES ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
endforeach()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/sound.cpp")
  target_sources(cintel PRIVATE src/sound.cpp)
  target_compile_definitions(cintel PRIVATE CINTEL_AUDIO)
endif()
