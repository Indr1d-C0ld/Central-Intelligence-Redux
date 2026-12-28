#include "sound.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <numbers>

namespace {
constexpr int rate = 22050;
constexpr int count = 7;
constexpr int samples(int ms) { return (rate * ms + 500) / 1000; }
constexpr std::array<int,count> duration{39,139,79,141,190,232,177};
constexpr std::array<int,count> cooldown{65,160,110,210,850,1200,240};
constexpr std::array<int,count> priority{0,2,2,2,1,3,2};
// Picco nominale su 127 passi positivi. Si lascia margine anche al ricampionamento.
constexpr std::array<int,count> peak{36,58,47,51,43,66,56};
struct Clip {
    std::array<Uint8,samples(232)> pcm{};
    Uint64 next = 0;
};
std::array<Clip,count> bank;
SDL_AudioStream *stream = nullptr;
int current = -1;
bool active = false;
bool initialized = false;

int volume() {
    const char* text = std::getenv("CINTEL_VOLUME");
    if (!text) return 70;
    int v = 0;
    auto end = text + std::strlen(text);
    auto result = std::from_chars(text, end, v);
    return result.ec == std::errc{} && result.ptr == end && v >= 0 && v <= 100 ? v : 70;
}

// Sintesi locale. Ogni suono combina transitori di contatti meccanici,
// risonanze smorzate e fruscio filtrato. Il tempo dei parametri è in ms.
void generate(int id) {
    std::array<double,samples(232)> waveform{};
    unsigned seed = 7193u + id;
    auto hit = [&](int start, int span, double hz, double endHz,
                   double level, double noise, double decay) {
        const int offset = samples(start);
        const int size = std::min(samples(span), samples(duration[id]) - offset);
        double filtered = 0;
        for (int i = 0; i < size; ++i) {
            double u = double(i) / (size - 1);
            // Integrazione della frequenza variabile per mantenere la fase continua.
            double phase = 2 * std::numbers::pi * i / rate * (hz + .5 * u * (endHz - hz));
            double tone = std::sin(phase) + .21 * std::sin(phase * 2.37);
            seed = 1664525u * seed + 1013904223u;
            filtered += .43 * (double(seed >> 8) / 8388608.0 - 1.0 - filtered);
            double env = std::min(1.,i/13.) * std::min(1.,(size-1-i)/67.) * std::exp(-decay * u);
            waveform[offset + i] += level * env * ((1-noise) * tone + noise * filtered);
        }
    };
    switch (id) {
    case 0: // Pennino sul vetro
        hit(0,22,2010,860,.85,.66,5);
        hit(8,31,525,360,.32,.5,5);
        break;
    case 1: // Interruttore a leva e chiusura del canale radio
        hit(0,40,630,290,1,.6,4);
        hit(12,101,1490,1170,.45,.91,1.5);
        hit(88,51,1580,690,.7,.42,4.5);
        break;
    case 2: // Impulso di conferma sul terminale
        hit(0,79,1080,1520,.7,.07,3.8);
        break;
    case 3: // Ronzio breve in discesa
        hit(0,141,248,112,.82,.16,2.1);
        hit(0,118,262,123,.3,.2,2.5);
        break;
    case 4: // Battute a intervalli irregolari, carrello di telescrivente
        for (int t : {0,37,63,112,151}) {
            hit(t,19,2140-t*3,970,.78,.85,4);
            hit(t+4,35,670+t,430,.47,.54,4);
        }
        break;
    case 5: // Ricevitore in allarme
        for (int t : {0,133}) {
            hit(t,99,790,1040,.9,.09,1.8);
            hit(t,99,1550,1780,.2,.1,2.3);
        }
        break;
    case 6: // Ricerca della testina sul floppy e scatto di arresto
        hit(0,154,124,96,.31,.52,1);
        for (int t : {0,16,33,51,73,98,130})
            hit(t,31,1250-t*5,340,.8,.62,5);
        hit(140,37,534,310,.69,.38,4);
        break;
    }
    const int n = samples(duration[id]);
    double maxAbs = 0;
    for (int i=0; i<n; ++i) maxAbs = std::max(maxAbs, std::abs(waveform[i]));
    const double scale = peak[id] / std::max(maxAbs,1e-8);
    for (int i=0; i<n; ++i)
        bank[id].pcm[i] = Uint8(128 + std::lround(waveform[i] * scale));
    bank[id].next = 0;
}
} // namespace

void soundInit() {
    soundClose();
    int gain = volume();
    if (!gain || !SDL_InitSubSystem(SDL_INIT_AUDIO)) return;
    initialized = true;
    SDL_AudioSpec format{SDL_AUDIO_U8,1,rate};
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&format,nullptr,nullptr);
    // Il guadagno si applica dopo la quantizzazione per conservare i suoni
    // discreti anche ai livelli 1 e 2 del volume utente.
    if (!stream || !SDL_SetAudioStreamGain(stream,gain/100.f) || !SDL_ResumeAudioStreamDevice(stream)) {
        soundClose();
        return;
    }
    for (int i=0; i<count; ++i) generate(i);
    active = true;
}

bool soundEnabled() { return active; }

void soundToggle() {
    if (!stream) return;
    active = !active;
    if (!active) {
        SDL_ClearAudioStream(stream);
        current = -1;
        for (auto& clip : bank) clip.next = 0;
    }
}

void soundPlay(int effect) {
    if (!active || effect < 0 || effect >= count) return;
    auto& clip = bank[effect];
    const auto now = SDL_GetTicks();
    if (now < clip.next) return;
    // Un unico effetto in volo. Nessuna coda di vecchi telex a velocità alta.
    if (current >= 0 && SDL_GetAudioStreamQueued(stream) > 0) {
        if (priority[effect] < priority[current]) return;
        SDL_ClearAudioStream(stream);
    }
    if (SDL_PutAudioStreamData(stream,clip.pcm.data(),samples(duration[effect]))) {
        SDL_FlushAudioStream(stream);
        clip.next = now + cooldown[effect];
        current = effect;
    }
}

void soundClose() {
    active = false;
    current = -1;
    if (stream) SDL_DestroyAudioStream(stream);
    stream = nullptr;
    if (initialized) SDL_QuitSubSystem(SDL_INIT_AUDIO);
    initialized = false;
}
