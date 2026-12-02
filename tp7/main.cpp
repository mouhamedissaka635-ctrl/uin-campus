#include "carte_campus.hpp"
#include <exception>
#include <iomanip>
#include <iostream>

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafétéria")) {
            std::cout << "Paiement refusé\n";
        }
        if (!carte.payer(4'000, "Reprographie")) {
            std::cout << "Paiement de 4 000 F refusé : solde insuffisant ("
                      << carte.solde() << " F)\n";
        }

        std::cout << "\nHistorique de la carte " << carte.numero() << " :\n";
        for (const auto& [type, montant, libelle, soldeApres] : carte.historique()) {
            const std::int64_t delta = (type == TypeOperation::Recharge) ? montant : -montant;
            std::cout << std::left << std::setw(14) << libelle
                      << std::right << std::showpos << std::setw(8) << delta << std::noshowpos
                      << " F   solde " << std::setw(7) << soldeApres << " F\n";
        }

        carte.bloquer();
        carte.recharger(1'000); // lève std::logic_error
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
    }
    return 0;
}
