// Ação original de Eduardo Bandeira.

#include "acoes/actions.hpp"

#include "acoes/comum.hpp"
#include "leitores/leitores.hpp"
#include "algoritmos/schedule.hpp"

// Minutos desde 00:00 em "HH:MM".
static std::string Clock(int minutes) {
    return TwoDigits(minutes / 60) + ":" + TwoDigits(minutes % 60);
}

void RunSchedule(const std::string& dataDir, std::ostream& out) {
    DadosCampus dados;
    if (!LoadCampus(out, dataDir, dados, false)) return;
    std::vector<Event> events;
    for (const Evento& e : dados.eventos) {
        events.push_back({e.inicio, e.fim, e.nome});
    }
    std::vector<Event> chosen = SelectMaxEvents(events);
    out << "\nAgenda máxima: " << chosen.size() << " de " << events.size() << " eventos\n";
    for (const Event& e : chosen) {
        out << "  " << Clock(e.start) << "-" << Clock(e.end) << "  " << e.name << '\n';
    }
}
