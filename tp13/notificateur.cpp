#include "notificateur.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

void Notificateur::envoyer(std::string_view destinataire, std::string_view message) {
    if (message.empty()) {
        throw std::invalid_argument("Message vide");
    }
    if (!destinataireValide(destinataire)) {
        std::ostringstream oss;
        oss << "Destinataire invalide pour " << canal() << " : " << destinataire;
        throw std::invalid_argument(oss.str());
    }
    transmettre(destinataire, message);
    ++nombreEnvois_;
}

bool NotificateurSMS::destinataireValide(std::string_view numero) const {
    constexpr std::string_view indicatif = "+227";
    if (numero.size() != indicatif.size() + 8) {
        return false;
    }
    if (numero.substr(0, indicatif.size()) != indicatif) {
        return false;
    }
    for (char c : numero.substr(indicatif.size())) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

void NotificateurSMS::transmettre(std::string_view numero, std::string_view message) {
    std::cout << "[SMS " << numero << "] " << message.substr(0, longueurMax) << '\n';
}

bool NotificateurCourriel::destinataireValide(std::string_view adresse) const {
    const auto arobase = adresse.find('@');
    return arobase != std::string_view::npos
        && arobase > 0
        && adresse.find('.', arobase) != std::string_view::npos;
}

void NotificateurCourriel::transmettre(std::string_view adresse, std::string_view message) {
    std::cout << "[Courriel " << adresse << "] " << message << '\n';
    dernierDestinataire_ = std::string{adresse};
}

bool NotificateurCourriel::accuseRecu(std::string_view adresse) const {
    return adresse == dernierDestinataire_;
}
