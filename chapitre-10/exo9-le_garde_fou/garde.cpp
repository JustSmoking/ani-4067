#include <iostream>
#include <string>

struct Session {
    bool frameOpen = false;
    int debuts = 0;
    int fins = 0;
    int refus = 0;

    bool Wait() {
        if (frameOpen) {
            ++refus;
            return false;
        }
        return true;
    }

    bool Begin() {
        if (frameOpen) {
            ++refus;
            return false;
        }
        frameOpen = true;
        ++debuts;
        return true;
    }

    bool End() {
        if (!frameOpen) {
            ++refus;
            return false;
        }
        frameOpen = false;
        ++fins;
        return true;
    }
};

class GardeTrame {
public:
    explicit GardeTrame(Session& session, bool active = true)
        : session_(session), active_(active) {}

    GardeTrame(const GardeTrame&) = delete;
    GardeTrame& operator=(const GardeTrame&) = delete;

    ~GardeTrame() {
        if (active_) {
            session_.End();
        }
    }

private:
    Session& session_;
    bool active_;
};

static void runWithoutGuard(const std::string& signs) {
    Session session;
    int images = 0;

    for (char c : signs) {
        bool waitOk = session.Wait();
        session.Begin();

        char path = c;
        if (!waitOk && (path == 'N' || path == 'C')) {
            path = 'V';
        }

        if (path == 'R') {
            break;
        }
        if (path == 'C') {
            continue;
        }
        if (path == 'N') {
            ++images;
        }

        session.End();
    }

    std::cout << "SANS DEBUTS " << session.debuts
              << " FINS " << session.fins
              << " REFUS " << session.refus
              << " IMAGES " << images
              << " OUVERTE " << (session.frameOpen ? "OUI" : "NON") << '\n';
}

static void runWithGuard(const std::string& signs) {
    Session session;
    int images = 0;

    for (char c : signs) {
        bool waitOk = session.Wait();
        bool beginOk = session.Begin();
        GardeTrame garde(session, beginOk);

        char path = c;
        if (!waitOk && (path == 'N' || path == 'C')) {
            path = 'V';
        }

        if (path == 'R') {
            break;
        }
        if (path == 'C') {
            continue;
        }
        if (path == 'N') {
            ++images;
        }
    }

    std::cout << "AVEC DEBUTS " << session.debuts
              << " FINS " << session.fins
              << " REFUS " << session.refus
              << " IMAGES " << images
              << " OUVERTE " << (session.frameOpen ? "OUI" : "NON") << '\n';
}

int main() {
    int T = 0;
    std::string signs;
    if (!(std::cin >> T)) {
        return 1;
    }
    if (T > 0) {
        std::cin >> signs;
    }

    runWithoutGuard(signs);
    runWithGuard(signs);

    return 0;
}
