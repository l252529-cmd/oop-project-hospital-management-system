/*
 * MediCore Hospital Management System - SFML 3.1.0 GUI
 *
 * HOW TO COMPILE (SFML 3.1.0):
 *   g++ khubaib.cpp -o medicore_gui -lsfml-graphics -lsfml-window -lsfml-system -std=c++17
 *
 * NOTE:
 *   - Place this file in the SAME folder as abdullah.cpp
 *   - abdullah.cpp must NOT define main() when included here.
 *     Add this at the TOP of abdullah.cpp:
 *
 *       #ifndef ABDULLAH_BACKEND_ONLY
 *       int main() { ... your original main ... }
 *       #endif
 *
 *   - Compile khubaib.cpp ONLY (it #includes abdullah.cpp with the guard).
 */

 // ── FIX: define guard BEFORE including abdullah.cpp so its main() is excluded ──
#define ABDULLAH_BACKEND_ONLY

// ── FIX: define _CRT_SECURE_NO_WARNINGS only once here, not in abdullah.cpp ──
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "abdullah.cpp"   // Reuse all backend logic (main() excluded via guard)

#include <string>
#include <vector>
#include <sstream>
#include <functional>
#include <fstream>

// ─────────────────────────────────────────────
//  COLOUR PALETTE  –  White & Maroon (Mehron) Theme
// ─────────────────────────────────────────────
const sf::Color C_BG{ 255, 250, 250, 255 };   // near-white background
const sf::Color C_PANEL{ 245, 235, 237, 255 };   // soft rose-white panels
const sf::Color C_ACCENT{ 130,   0,  30, 255 };   // deep maroon (primary accent)
const sf::Color C_ACCENT2{ 180,  30,  55, 255 };   // lighter maroon (hover/secondary)
const sf::Color C_WHITE{ 30,  10,  15, 255 };   // near-black for primary text
const sf::Color C_GREY{ 120,  70,  80, 255 };   // muted maroon-grey for secondary text
const sf::Color C_RED{ 200,  20,  20, 255 };   // error red
const sf::Color C_GREEN{ 0, 140,  70, 255 };   // success green
const sf::Color C_YELLOW{ 180, 100,   0, 255 };   // warning amber
const sf::Color C_DARKPANEL{ 110,   0,  20, 255 };   // dark maroon for header bar
const sf::Color C_HOVER{ 130,   0,  30,  35 };   // maroon hover tint

// ─────────────────────────────────────────────
//  GLOBAL FONT  (must be loaded before any sf::Text is constructed)
// ─────────────────────────────────────────────
sf::Font gFont;

// ─────────────────────────────────────────────
//  HELPER: make text
//  FIX: sf::Text in SFML 3 requires (font, string, size) — no default ctor.
// ─────────────────────────────────────────────
sf::Text makeText(const std::string& str, unsigned size,
    sf::Color col = { 30, 10, 15, 255 },
    float x = 0.f, float y = 0.f)
{
    sf::Text t(gFont, str, size);   // SFML 3 constructor
    t.setFillColor(col);
    t.setPosition({ x, y });
    return t;
}

// ─────────────────────────────────────────────
//  HELPER: draw panel (filled rectangle)
// ─────────────────────────────────────────────
void drawPanel(sf::RenderWindow& w, float x, float y,
    float width, float height, sf::Color col)
{
    sf::RectangleShape rect({ width, height });
    rect.setPosition({ x, y });
    rect.setFillColor(col);
    w.draw(rect);
}

// ─────────────────────────────────────────────
//  BUTTON
// ─────────────────────────────────────────────
struct Button {
    sf::RectangleShape box;
    sf::Text           label;
    sf::Color          normal, hover;
    bool               hovered = false;
    bool               valid = false;

    Button() : label(gFont, "", 16) {}

    Button(const std::string& text, float x, float y,
        float w, float h, unsigned fontSize = 16,
        sf::Color n = { 130, 0, 30, 255 },
        sf::Color hov = { 180, 30, 55, 255 })
        : normal(n), hover(hov), valid(true),
        label(gFont, text, fontSize)
    {
        box.setSize({ w, h });
        box.setPosition({ x, y });
        box.setFillColor(n);

        // button text in white so it's readable on maroon
        label.setFillColor({ 255, 248, 250, 255 });
        auto b = label.getLocalBounds();
        label.setOrigin({ b.position.x + b.size.x / 2.f,
                         b.position.y + b.size.y / 2.f });
        label.setPosition({ x + w / 2.f, y + h / 2.f });
    }

    void update(sf::Vector2f mouse) {
        if (!valid) return;
        hovered = box.getGlobalBounds().contains(mouse);
        box.setFillColor(hovered ? hover : normal);
    }

    bool clicked(sf::Vector2f mouse) const {
        return valid && box.getGlobalBounds().contains(mouse);
    }

    void draw(sf::RenderWindow& w) {
        if (!valid) return;
        w.draw(box);
        w.draw(label);
    }
};

// ─────────────────────────────────────────────
//  INPUT FIELD
// ─────────────────────────────────────────────
struct InputField {
    sf::RectangleShape box;
    sf::Text           text;
    sf::Text           placeholder;
    std::string        value;
    std::string        hint;
    bool               focused = false;
    bool               isSecret = false;
    sf::Clock          cursor;

    InputField()
        : text(gFont, "", 15),
        placeholder(gFont, "", 15)
    {
    }

    InputField(const std::string& ph, float x, float y,
        float w, float h, bool secret = false)
        : hint(ph), isSecret(secret),
        text(gFont, "", 15),
        placeholder(gFont, ph, 15)
    {
        box.setSize({ w, h });
        box.setPosition({ x, y });
        box.setFillColor({ 255, 248, 250, 255 });   // white field
        box.setOutlineThickness(1.5f);
        box.setOutlineColor({ 180, 150, 155, 255 }); // rose-grey border

        text.setFillColor({ 30, 10, 15, 255 });      // dark text
        text.setPosition({ x + 10.f, y + h / 2.f - 9.f });

        placeholder.setFillColor({ 160, 110, 120, 255 }); // muted maroon placeholder
        placeholder.setPosition({ x + 10.f, y + h / 2.f - 9.f });
    }

    void handleEvent(const sf::Event& ev) {
        if (const auto* te = ev.getIf<sf::Event::TextEntered>()) {
            if (!focused) return;
            auto c = te->unicode;
            if (c == 8 && !value.empty()) value.pop_back();
            else if (c >= 32 && c < 127)  value += static_cast<char>(c);
        }
        if (const auto* mp = ev.getIf<sf::Event::MouseButtonPressed>()) {
            if (mp->button == sf::Mouse::Button::Left) {
                focused = box.getGlobalBounds().contains(
                    sf::Vector2f(static_cast<float>(mp->position.x),
                        static_cast<float>(mp->position.y)));
            }
        }
    }

    void draw(sf::RenderWindow& w) {
        box.setOutlineColor(focused ? sf::Color{ 130, 0, 30, 255 }
        : sf::Color{ 180, 150, 155, 255 });
        w.draw(box);

        if (value.empty()) {
            w.draw(placeholder);
        }
        else {
            std::string display = isSecret ? std::string(value.size(), '*') : value;
            text.setString(display);
            w.draw(text);
        }

        // Blinking cursor
        if (focused && cursor.getElapsedTime().asMilliseconds() % 1000 < 500) {
            std::string display = isSecret ? std::string(value.size(), '*') : value;
            float cx = box.getPosition().x + 10.f + display.size() * 8.5f;
            float cy = box.getPosition().y + 8.f;
            sf::RectangleShape cur({ 2.f, 18.f });
            cur.setPosition({ cx, cy });
            cur.setFillColor({ 130, 0, 30, 255 });
            w.draw(cur);
        }
    }
};

// ─────────────────────────────────────────────
//  SCROLLABLE TEXT BOX
// ─────────────────────────────────────────────
struct TextBox {
    sf::RectangleShape bg;
    std::vector<std::string> lines;
    int      scrollOffset = 0;
    float    x, y, w, h;
    unsigned fontSize;

    TextBox(float x, float y, float w, float h, unsigned fs = 13)
        : x(x), y(y), w(w), h(h), fontSize(fs)
    {
        bg.setSize({ w, h });
        bg.setPosition({ x, y });
        bg.setFillColor({ 255, 245, 247, 200 });  // very light rose
        bg.setOutlineThickness(1.f);
        bg.setOutlineColor({ 180, 130, 140, 255 });
    }

    void clear() { lines.clear(); scrollOffset = 0; }

    void addLine(const std::string& line) {
        std::string l = line;
        while (l.size() > 88) {
            lines.push_back(l.substr(0, 88));
            l = "  " + l.substr(88);
        }
        lines.push_back(l);
    }

    void scroll(int delta) {
        scrollOffset -= delta;
        if (scrollOffset < 0) scrollOffset = 0;
        int maxScroll = (int)lines.size() - (int)(h / (fontSize + 4));
        if (scrollOffset > maxScroll && maxScroll > 0)
            scrollOffset = maxScroll;
    }

    void draw(sf::RenderWindow& win) {
        win.draw(bg);
        float lineH = fontSize + 5.f;
        int   visible = static_cast<int>(h / lineH);

        for (int i = scrollOffset;
            i < (int)lines.size() && i < scrollOffset + visible; i++)
        {
            sf::Color col = { 30, 10, 15, 255 };  // default dark text
            if (lines[i].find("Error") != std::string::npos ||
                lines[i].find("failed") != std::string::npos)
                col = { 200, 20, 20, 255 };
            else if (lines[i].find("success") != std::string::npos ||
                lines[i].find("confirmed") != std::string::npos ||
                lines[i].find("paid") != std::string::npos)
                col = { 0, 140, 70, 255 };
            else if (lines[i].find("===") != std::string::npos ||
                lines[i].find("---") != std::string::npos)
                col = { 130, 0, 30, 255 };  // maroon for headers

            auto t = makeText(lines[i], fontSize, col,
                x + 8.f,
                y + 6.f + (i - scrollOffset) * lineH);
            win.draw(t);
        }
    }
};

// ─────────────────────────────────────────────
//  SCREENS
// ─────────────────────────────────────────────
enum class Screen {
    Login,
    PatientMenu, DoctorMenu, AdminMenu,
    Register,
    BookAppt, CancelAppt, ViewAppts, MedRecords,
    ViewBills, PayBill, TopUp,
    DocToday, DocComplete, DocNoShow, DocPrescribe, DocHistory,
    AdminAddDoc, AdminRemoveDoc, AdminViewPatients, AdminViewDoctors,
    AdminViewAppts, AdminUnpaidBills, AdminDischarge, AdminRevenue, AdminSecLog
};

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main()
{
    loadAll();

    sf::RenderWindow window(
        sf::VideoMode({ 1100u, 720u }),
        "MediCore Hospital Management System",
        sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // ── Load font BEFORE constructing any sf::Text ──
    bool fontLoaded =
        gFont.openFromFile("C:/Windows/Fonts/segoeui.ttf") ||
        gFont.openFromFile("C:/Windows/Fonts/arial.ttf") ||
        gFont.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf") ||
        gFont.openFromFile("/System/Library/Fonts/Helvetica.ttc") ||
        gFont.openFromFile("arial.ttf");

    if (!fontLoaded)
        return 1;

    // ── State ────────────────────────────────────
    Screen   screen = Screen::Login;
    Patient* currentPatient = nullptr;
    Doctor* currentDoctor = nullptr;
    int      failedLogins = 0;
    std::string statusMsg;
    sf::Color   statusCol = C_WHITE;
    bool        locked = false;

    TextBox output(20.f, 180.f, 1060.f, 480.f, 13);

    auto setStatus = [&](const std::string& msg, bool isError = false) {
        statusMsg = msg;
        statusCol = isError ? C_RED : C_GREEN;
        };

    std::ostringstream coutBuf;
    std::streambuf* oldCout = std::cout.rdbuf(coutBuf.rdbuf());

    auto flushOutput = [&]() {
        std::string data = coutBuf.str();
        coutBuf.str("");
        if (data.empty()) return;
        std::istringstream ss(data);
        std::string line;
        while (std::getline(ss, line)) output.addLine(line);
        };

    // ── LOGIN SCREEN ─────────────────────────────
    InputField loginId("ID (number)", 350.f, 260.f, 400.f, 40.f);
    InputField loginPass("Password", 350.f, 320.f, 400.f, 40.f, true);

    Button btnPatientLogin("Patient Login", 350.f, 390.f, 120.f, 38.f, 15);
    Button btnDoctorLogin("Doctor Login", 490.f, 390.f, 120.f, 38.f, 15);
    // Admin button — slightly darker maroon variant
    Button btnAdminLogin("Admin Login", 630.f, 390.f, 120.f, 38.f, 15,
        { 80, 0, 15, 255 }, { 110, 0, 25, 255 });
    // Register button — green tones kept as-is for contrast
    Button btnRegister("New Patient", 350.f, 450.f, 400.f, 38.f, 15,
        { 20, 80, 50, 255 }, { 30, 120, 70, 255 });
    Button btnExit("Exit", 475.f, 510.f, 150.f, 36.f, 14,
        { 60, 20, 20, 255 }, { 100, 30, 30, 255 });

    // ── REGISTER SCREEN ──────────────────────────
    InputField regName("Full Name", 300.f, 160.f, 500.f, 38.f);
    InputField regAge("Age", 300.f, 215.f, 240.f, 38.f);
    InputField regGender("Gender (M/F)", 560.f, 215.f, 240.f, 38.f);
    InputField regContact("Contact (11 digits)", 300.f, 270.f, 500.f, 38.f);
    InputField regPass("Password (min 6)", 300.f, 325.f, 500.f, 38.f, true);
    Button btnDoRegister("Register", 300.f, 385.f, 240.f, 38.f, 15);
    Button btnRegBack("Back", 560.f, 385.f, 240.f, 38.f, 15,
        { 100, 60, 65, 255 }, { 130, 80, 85, 255 });

    // ── PATIENT MENU ─────────────────────────────
    std::vector<Button> patBtns;
    {
        const char* labels[] = {
            "Book Appointment","Cancel Appointment","My Appointments",
            "Medical Records","View Bills","Pay Bill","Top Up Balance","Logout"
        };
        for (int i = 0; i < 8; i++) {
            float bx = 20.f + (i % 4) * 265.f;
            float by = 100.f + (i / 4) * 55.f;
            patBtns.emplace_back(labels[i], bx, by, 250.f, 42.f, 14);
        }
    }

    // ── DOCTOR MENU ──────────────────────────────
    std::vector<Button> docBtns;
    {
        const char* labels[] = {
            "Today's Appointments","Mark Completed","Mark No-Show",
            "Write Prescription","Patient History","Logout"
        };
        for (int i = 0; i < 6; i++) {
            float bx = 20.f + (i % 3) * 358.f;
            float by = 100.f + (i / 3) * 55.f;
            docBtns.emplace_back(labels[i], bx, by, 340.f, 42.f, 14);
        }
    }

    // ── ADMIN MENU ───────────────────────────────
    std::vector<Button> adminBtns;
    {
        const char* labels[] = {
            "Add Doctor","Remove Doctor","View Patients",
            "View Doctors","All Appointments","Unpaid Bills",
            "Discharge Patient","Daily Revenue","Security Log","Logout"
        };
        for (int i = 0; i < 10; i++) {
            float bx = 20.f + (i % 5) * 215.f;
            float by = 100.f + (i / 5) * 55.f;
            adminBtns.emplace_back(labels[i], bx, by, 200.f, 42.f, 13);
        }
    }

    // ── Generic form fields ───────────────────────
    std::vector<InputField> formFields;
    std::vector<std::string> formLabels;
    Button btnFormSubmit("Submit", 560.f, 650.f, 150.f, 36.f, 15);
    Button btnFormBack("Back", 730.f, 650.f, 150.f, 36.f, 15,
        { 100, 60, 65, 255 }, { 130, 80, 85, 255 });

    auto setupForm = [&](std::vector<std::pair<std::string, bool>> fields) {
        formFields.clear(); formLabels.clear();
        for (int i = 0; i < (int)fields.size(); i++) {
            formLabels.push_back(fields[i].first);
            formFields.emplace_back(
                fields[i].first,
                560.f, 170.f + i * 70.f,
                500.f, 38.f, fields[i].second);
        }
        };

    auto formVal = [&](int i) -> std::string {
        if (i < (int)formFields.size()) return formFields[i].value;
        return "";
        };

    // ─────────────────────────────────────────────
    //  MAIN LOOP
    // ─────────────────────────────────────────────
    while (window.isOpen())
    {
        sf::Vector2f mouse = sf::Vector2f(sf::Mouse::getPosition(window));

        while (const std::optional<sf::Event> ev = window.pollEvent())
        {
            if (ev->is<sf::Event::Closed>()) {
                std::cout.rdbuf(oldCout);
                window.close();
            }

            if (const auto* sw = ev->getIf<sf::Event::MouseWheelScrolled>())
                output.scroll(static_cast<int>(sw->delta));

            if (screen == Screen::Login) {
                loginId.handleEvent(*ev);
                loginPass.handleEvent(*ev);
            }
            else if (screen == Screen::Register) {
                regName.handleEvent(*ev);
                regAge.handleEvent(*ev);
                regGender.handleEvent(*ev);
                regContact.handleEvent(*ev);
                regPass.handleEvent(*ev);
            }
            else {
                for (auto& f : formFields) f.handleEvent(*ev);
            }

            if (const auto* mp = ev->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mp->button != sf::Mouse::Button::Left) continue;
                sf::Vector2f mpos(static_cast<float>(mp->position.x),
                    static_cast<float>(mp->position.y));

                // ── LOGIN ──
                if (screen == Screen::Login)
                {
                    if (locked) continue;

                    auto tryLogin = [&](int roleChoice) {
                        std::string idStr = loginId.value;
                        std::string passStr = loginPass.value;
                        if (idStr.empty() || passStr.empty()) {
                            setStatus("Please fill in ID and password.", true); return;
                        }
                        int uid = 0;
                        try { uid = std::stoi(idStr); }
                        catch (...) { setStatus("ID must be a number.", true); return; }

                        if (roleChoice == 1) {
                            Patient* p = gPatients.findById(uid);
                            if (p && strcmp(p->getPassword(), passStr.c_str()) == 0) {
                                currentPatient = p; failedLogins = 0;
                                screen = Screen::PatientMenu; output.clear();
                                setStatus("Welcome, " + std::string(p->getName()) + "!");
                            }
                            else {
                                failedLogins++;
                                setStatus("Invalid patient credentials. Attempt " +
                                    std::to_string(failedLogins) + "/3", true);
                            }
                        }
                        else if (roleChoice == 2) {
                            Doctor* d = gDoctors.findById(uid);
                            if (d && strcmp(d->getPassword(), passStr.c_str()) == 0) {
                                currentDoctor = d; failedLogins = 0;
                                screen = Screen::DoctorMenu; output.clear();
                                setStatus("Welcome, Dr. " + std::string(d->getName()) + "!");
                            }
                            else {
                                failedLogins++;
                                setStatus("Invalid doctor credentials. Attempt " +
                                    std::to_string(failedLogins) + "/3", true);
                            }
                        }
                        else if (roleChoice == 3) {
                            if (gAdmin.getId() == uid &&
                                strcmp(gAdmin.getPassword(), passStr.c_str()) == 0) {
                                failedLogins = 0;
                                screen = Screen::AdminMenu; output.clear();
                                setStatus("Admin panel opened.");
                            }
                            else {
                                failedLogins++;
                                setStatus("Invalid admin credentials. Attempt " +
                                    std::to_string(failedLogins) + "/3", true);
                                FileHandler::logSecurityEvent("Admin", uid, "FAILED LOGIN");
                            }
                        }
                        if (failedLogins >= 3) {
                            locked = true;
                            setStatus("ACCOUNT LOCKED. Contact administrator.", true);
                        }
                        };

                    if (btnPatientLogin.clicked(mpos)) tryLogin(1);
                    else if (btnDoctorLogin.clicked(mpos))  tryLogin(2);
                    else if (btnAdminLogin.clicked(mpos))   tryLogin(3);
                    else if (btnRegister.clicked(mpos)) {
                        screen = Screen::Register;
                        regName.value = regAge.value = regGender.value =
                            regContact.value = regPass.value = "";
                        setStatus("");
                    }
                    else if (btnExit.clicked(mpos)) window.close();
                }

                // ── REGISTER ──
                else if (screen == Screen::Register)
                {
                    if (btnDoRegister.clicked(mpos)) {
                        std::string nm = regName.value, ag = regAge.value,
                            gen = regGender.value, cont = regContact.value,
                            pw = regPass.value;
                        if (nm.empty() || ag.empty() || gen.empty() || cont.empty() || pw.empty()) {
                            setStatus("All fields are required.", true);
                        }
                        else {
                            int age = 0;
                            try { age = std::stoi(ag); }
                            catch (...) { setStatus("Age must be a number.", true); goto skip_reg; }
                            if (!Validator::validateContact(cont.c_str()))
                                setStatus("Contact must be exactly 11 digits.", true);
                            else if (!Validator::validatePassword(pw.c_str()))
                                setStatus("Password must be at least 6 characters.", true);
                            else {
                                Patient p;
                                p.setData(nextPatientId(), nm.c_str(), age,
                                    gen.c_str(), cont.c_str(), pw.c_str(), 0.0f);
                                gPatients.add(p);
                                FileHandler::savePatients(gPatients);
                                setStatus("Registration successful! Your ID: " +
                                    std::to_string(p.getId()));
                                screen = Screen::Login;
                                loginId.value = std::to_string(p.getId());
                                loginPass.value = "";
                            }
                        }
                    skip_reg:;
                    }
                    else if (btnRegBack.clicked(mpos)) {
                        screen = Screen::Login; setStatus("");
                    }
                }

                // ── PATIENT MENU ──
                else if (screen == Screen::PatientMenu)
                {
                    if (patBtns[0].clicked(mpos)) {
                        screen = Screen::BookAppt;
                        setupForm({ {"Doctor ID",false},{"Date (DD-MM-YYYY)",false},
                                   {"Time Slot (09:00-16:00)",false} });
                        output.clear();
                        output.addLine("=== Available Doctors ===");
                        for (int i = 0; i < gDoctors.size(); i++) {
                            std::ostringstream os;
                            os << "ID: " << gDoctors[i].getId()
                                << " | Dr. " << gDoctors[i].getName()
                                << " | " << gDoctors[i].getSpec()
                                << " | Fee: PKR " << gDoctors[i].getFee();
                            output.addLine(os.str());
                        }
                    }
                    else if (patBtns[1].clicked(mpos)) {
                        screen = Screen::CancelAppt;
                        setupForm({ {"Appointment ID to cancel",false} });
                        output.clear();
                        output.addLine("=== Your Pending Appointments ===");
                        for (int i = 0; i < gAppointments.size(); i++) {
                            if (gAppointments[i].getPatientId() == currentPatient->getId()
                                && strcmp(gAppointments[i].getStatus(), "pending") == 0) {
                                std::ostringstream os;
                                os << "ID: " << gAppointments[i].getId()
                                    << " | Date: " << gAppointments[i].getDate()
                                    << " | Slot: " << gAppointments[i].getSlot();
                                output.addLine(os.str());
                            }
                        }
                    }
                    else if (patBtns[2].clicked(mpos)) {
                        screen = Screen::ViewAppts; output.clear();
                        output.addLine("=== Your Appointment History ===");
                        for (int i = 0; i < gAppointments.size(); i++) {
                            if (gAppointments[i].getPatientId() == currentPatient->getId()) {
                                Doctor* d = gDoctors.findById(gAppointments[i].getDoctorId());
                                std::ostringstream os;
                                os << "Appt#" << gAppointments[i].getId()
                                    << " | " << gAppointments[i].getDate()
                                    << " " << gAppointments[i].getSlot()
                                    << " | Status: " << gAppointments[i].getStatus();
                                if (d) os << " | Dr. " << d->getName();
                                output.addLine(os.str());
                            }
                        }
                    }
                    else if (patBtns[3].clicked(mpos)) {
                        screen = Screen::MedRecords; output.clear();
                        output.addLine("=== Your Medical Records ===");
                        for (int i = 0; i < gPrescriptions.size(); i++) {
                            if (gPrescriptions[i].getPatientId() == currentPatient->getId()) {
                                Doctor* d = gDoctors.findById(gPrescriptions[i].getDoctorId());
                                std::ostringstream os;
                                os << "Date: " << gPrescriptions[i].getDate()
                                    << " | Dr. " << (d ? d->getName() : "?")
                                    << " | Medicines: " << gPrescriptions[i].getMedicines()
                                    << " | Notes: " << gPrescriptions[i].getNotes();
                                output.addLine(os.str());
                            }
                        }
                    }
                    else if (patBtns[4].clicked(mpos)) {
                        screen = Screen::ViewBills; output.clear();
                        output.addLine("=== Your Bills ===");
                        float outstanding = 0.f;
                        for (int i = 0; i < gBills.size(); i++) {
                            if (gBills[i].getPatientId() == currentPatient->getId()) {
                                std::ostringstream os;
                                os << "Bill#" << gBills[i].getId()
                                    << " | Appt#" << gBills[i].getApptId()
                                    << " | PKR " << gBills[i].getAmount()
                                    << " | " << gBills[i].getStatus()
                                    << " | " << gBills[i].getDate();
                                output.addLine(os.str());
                                if (strcmp(gBills[i].getStatus(), "unpaid") == 0)
                                    outstanding += gBills[i].getAmount();
                            }
                        }
                        std::ostringstream os;
                        os << "--- Total Outstanding: PKR " << outstanding << " ---";
                        output.addLine(os.str());
                    }
                    else if (patBtns[5].clicked(mpos)) {
                        screen = Screen::PayBill;
                        setupForm({ {"Bill ID to pay",false} });
                        output.clear();
                        output.addLine("=== Unpaid Bills ===");
                        for (int i = 0; i < gBills.size(); i++) {
                            if (gBills[i].getPatientId() == currentPatient->getId()
                                && strcmp(gBills[i].getStatus(), "unpaid") == 0) {
                                std::ostringstream os;
                                os << "Bill#" << gBills[i].getId()
                                    << " | PKR " << gBills[i].getAmount()
                                    << " | " << gBills[i].getDate();
                                output.addLine(os.str());
                            }
                        }
                        std::ostringstream os;
                        os << "Your Balance: PKR " << currentPatient->getBalance();
                        output.addLine(os.str());
                    }
                    else if (patBtns[6].clicked(mpos)) {
                        screen = Screen::TopUp;
                        setupForm({ {"Amount to add (PKR)",false} });
                        output.clear();
                        std::ostringstream os;
                        os << "Current Balance: PKR " << currentPatient->getBalance();
                        output.addLine(os.str());
                    }
                    else if (patBtns[7].clicked(mpos)) {
                        currentPatient = nullptr;
                        screen = Screen::Login;
                        loginId.value = loginPass.value = "";
                        setStatus("Logged out successfully."); output.clear();
                    }
                }

                // ── FORM SUBMIT ──
                else if (btnFormSubmit.clicked(mpos))
                {
                    if (screen == Screen::BookAppt) {
                        int docId = 0;
                        try { docId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Doctor ID must be a number.", true); goto done; }
                        Doctor* doc = gDoctors.findById(docId);
                        if (!doc) { setStatus("Doctor not found.", true); goto done; }
                        std::string dateS = formVal(1), slotS = formVal(2);
                        if (!Validator::validateDate(dateS.c_str())) {
                            setStatus("Invalid date. Use DD-MM-YYYY.", true); goto done;
                        }
                        if (!Validator::validateTimeSlot(slotS.c_str())) {
                            setStatus("Invalid slot. Use 09:00 to 16:00.", true); goto done;
                        }
                        for (int j = 0; j < gAppointments.size(); j++) {
                            if (gAppointments[j].getDoctorId() == docId &&
                                strcmp(gAppointments[j].getDate(), dateS.c_str()) == 0 &&
                                strcmp(gAppointments[j].getSlot(), slotS.c_str()) == 0 &&
                                strcmp(gAppointments[j].getStatus(), "cancelled") != 0) {
                                setStatus("Slot already booked! Choose another.", true);
                                goto done;
                            }
                        }
                        if (currentPatient->getBalance() < doc->getFee()) {
                            setStatus("Insufficient balance! Top up first.", true); goto done;
                        }
                        *currentPatient -= doc->getFee();
                        Appointment a;
                        a.setId(nextApptId()); a.setPatientId(currentPatient->getId());
                        a.setDoctorId(docId); a.setDate(dateS.c_str());
                        a.setSlot(slotS.c_str()); a.setStatus("pending");
                        gAppointments.add(a);
                        Bill b2;
                        b2.setId(nextBillId()); b2.setPatientId(currentPatient->getId());
                        b2.setApptId(a.getId()); b2.setAmount(doc->getFee());
                        b2.setStatus("unpaid"); b2.setDate(dateS.c_str());
                        gBills.add(b2);
                        FileHandler::savePatients(gPatients);
                        FileHandler::saveAppointments(gAppointments);
                        FileHandler::saveBills(gBills);
                        setStatus("Appointment confirmed! ID: " + std::to_string(a.getId()));
                        screen = Screen::PatientMenu;
                    }
                    else if (screen == Screen::CancelAppt) {
                        int apptId = 0;
                        try { apptId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Appointment ID.", true); goto done; }
                        Appointment* a = gAppointments.findById(apptId);
                        if (!a || a->getPatientId() != currentPatient->getId() ||
                            strcmp(a->getStatus(), "pending") != 0) {
                            setStatus("Invalid appointment.", true); goto done;
                        }
                        Doctor* doc = gDoctors.findById(a->getDoctorId());
                        float fee = doc ? doc->getFee() : 0.f;
                        a->setStatus("cancelled");
                        for (int i = 0; i < gBills.size(); i++)
                            if (gBills[i].getApptId() == apptId)
                                gBills[i].setStatus("cancelled");
                        *currentPatient += fee;
                        FileHandler::savePatients(gPatients); FileHandler::saveAppointments(gAppointments);
                        FileHandler::saveBills(gBills);
                        setStatus("Appointment cancelled. PKR " + std::to_string((int)fee) + " refunded.");
                        screen = Screen::PatientMenu;
                    }
                    else if (screen == Screen::PayBill) {
                        int billId = 0;
                        try { billId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Bill ID.", true); goto done; }
                        Bill* b2 = gBills.findById(billId);
                        if (!b2 || b2->getPatientId() != currentPatient->getId() ||
                            strcmp(b2->getStatus(), "unpaid") != 0) {
                            setStatus("Invalid Bill ID.", true); goto done;
                        }
                        if (currentPatient->getBalance() < b2->getAmount()) {
                            setStatus("Insufficient balance!", true); goto done;
                        }
                        *currentPatient -= b2->getAmount();
                        b2->setStatus("paid");
                        FileHandler::savePatients(gPatients); FileHandler::saveBills(gBills);
                        setStatus("Payment successful! Balance: PKR " +
                            std::to_string((int)currentPatient->getBalance()));
                        screen = Screen::PatientMenu;
                    }
                    else if (screen == Screen::TopUp) {
                        float amt = 0.f;
                        try { amt = std::stof(formVal(0)); }
                        catch (...) { setStatus("Enter valid amount.", true); goto done; }
                        if (amt <= 0) { setStatus("Amount must be positive.", true); goto done; }
                        *currentPatient += amt;
                        FileHandler::savePatients(gPatients);
                        setStatus("Balance updated! New Balance: PKR " +
                            std::to_string((int)currentPatient->getBalance()));
                        screen = Screen::PatientMenu;
                    }
                    else if (screen == Screen::DocComplete || screen == Screen::DocNoShow) {
                        int apptId = 0;
                        try { apptId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Appointment ID.", true); goto done; }
                        Appointment* a = gAppointments.findById(apptId);
                        const char* today = "12-05-2026";
                        if (!a || a->getDoctorId() != currentDoctor->getId() ||
                            strcmp(a->getDate(), today) != 0 ||
                            strcmp(a->getStatus(), "pending") != 0) {
                            setStatus("Must be today's pending appointment of yours.", true);
                            goto done;
                        }
                        if (screen == Screen::DocComplete) {
                            a->setStatus("completed");
                            FileHandler::saveAppointments(gAppointments);
                            setStatus("Appointment #" + std::to_string(apptId) + " marked complete.");
                        }
                        else {
                            a->setStatus("noshow");
                            for (int i = 0; i < gBills.size(); i++)
                                if (gBills[i].getApptId() == apptId)
                                    gBills[i].setStatus("cancelled");
                            FileHandler::saveAppointments(gAppointments);
                            FileHandler::saveBills(gBills);
                            setStatus("Appointment #" + std::to_string(apptId) + " marked no-show.");
                        }
                        screen = Screen::DoctorMenu;
                    }
                    else if (screen == Screen::DocPrescribe) {
                        int apptId = 0;
                        try { apptId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Appointment ID.", true); goto done; }
                        std::string meds = formVal(1), notes = formVal(2);
                        Appointment* a = gAppointments.findById(apptId);
                        if (!a || a->getDoctorId() != currentDoctor->getId() ||
                            strcmp(a->getStatus(), "completed") != 0) {
                            setStatus("Must be your completed appointment.", true); goto done;
                        }
                        bool exists = false;
                        for (int i = 0; i < gPrescriptions.size(); i++)
                            if (gPrescriptions[i].getApptId() == apptId) { exists = true; break; }
                        if (exists) { setStatus("Prescription already exists.", true); goto done; }
                        Prescription pr;
                        pr.setId(nextPrescId()); pr.setApptId(apptId);
                        pr.setPatientId(a->getPatientId()); pr.setDoctorId(currentDoctor->getId());
                        pr.setDate("12-05-2026");
                        pr.setMedicines(meds.c_str()); pr.setNotes(notes.c_str());
                        gPrescriptions.add(pr);
                        FileHandler::savePrescriptions(gPrescriptions);
                        setStatus("Prescription saved!"); screen = Screen::DoctorMenu;
                    }
                    else if (screen == Screen::DocHistory) {
                        int patId = 0;
                        try { patId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Patient ID.", true); goto done; }
                        Patient* p = gPatients.findById(patId);
                        if (!p) { setStatus("Patient not found.", true); goto done; }
                        bool auth = false;
                        for (int i = 0; i < gAppointments.size(); i++)
                            if (gAppointments[i].getPatientId() == patId &&
                                gAppointments[i].getDoctorId() == currentDoctor->getId() &&
                                strcmp(gAppointments[i].getStatus(), "completed") == 0)
                            {
                                auth = true; break;
                            }
                        if (!auth) { setStatus("No completed appointment with this patient.", true); goto done; }
                        output.clear();
                        output.addLine("=== Medical Records for " + std::string(p->getName()) + " ===");
                        for (int i = 0; i < gPrescriptions.size(); i++) {
                            if (gPrescriptions[i].getPatientId() == patId &&
                                gPrescriptions[i].getDoctorId() == currentDoctor->getId()) {
                                std::ostringstream os;
                                os << "Date: " << gPrescriptions[i].getDate()
                                    << " | Medicines: " << gPrescriptions[i].getMedicines()
                                    << " | Notes: " << gPrescriptions[i].getNotes();
                                output.addLine(os.str());
                            }
                        }
                        setStatus("Records loaded.");
                    }
                    else if (screen == Screen::AdminAddDoc) {
                        std::string nm = formVal(0), sp = formVal(1), ct = formVal(2),
                            pw = formVal(3), feeS = formVal(4);
                        float fee = 0.f;
                        try { fee = std::stof(feeS); }
                        catch (...) { setStatus("Fee must be a number.", true); goto done; }
                        if (!Validator::validateContact(ct.c_str()))
                        {
                            setStatus("Contact must be 11 digits.", true); goto done;
                        }
                        if (!Validator::validatePassword(pw.c_str()))
                        {
                            setStatus("Password min 6 chars.", true); goto done;
                        }
                        Doctor newDoc;
                        newDoc.setData(nextDoctorId(), nm.c_str(), sp.c_str(),
                            ct.c_str(), pw.c_str(), fee);
                        gDoctors.add(newDoc);
                        FileHandler::saveDoctors(gDoctors);
                        setStatus("Dr. " + nm + " added! ID: " + std::to_string(newDoc.getId()));
                        screen = Screen::AdminMenu;
                    }
                    else if (screen == Screen::AdminRemoveDoc) {
                        int docId = 0;
                        try { docId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Doctor ID.", true); goto done; }
                        for (int i = 0; i < gAppointments.size(); i++)
                            if (gAppointments[i].getDoctorId() == docId &&
                                strcmp(gAppointments[i].getStatus(), "pending") == 0)
                            {
                                setStatus("Doctor has pending appointments.", true); goto done;
                            }
                        if (gDoctors.removeById(docId)) {
                            FileHandler::saveDoctors(gDoctors);
                            setStatus("Doctor removed.");
                        }
                        else setStatus("Doctor not found.", true);
                        screen = Screen::AdminMenu;
                    }
                    else if (screen == Screen::AdminDischarge) {
                        int patId = 0;
                        try { patId = std::stoi(formVal(0)); }
                        catch (...) { setStatus("Enter valid Patient ID.", true); goto done; }
                        Patient* p = gPatients.findById(patId);
                        if (!p) { setStatus("Patient not found.", true); goto done; }
                        for (int i = 0; i < gBills.size(); i++)
                            if (gBills[i].getPatientId() == patId &&
                                strcmp(gBills[i].getStatus(), "unpaid") == 0)
                            {
                                setStatus("Patient has unpaid bills.", true); goto done;
                            }
                        for (int i = 0; i < gAppointments.size(); i++)
                            if (gAppointments[i].getPatientId() == patId &&
                                strcmp(gAppointments[i].getStatus(), "pending") == 0)
                            {
                                setStatus("Patient has pending appointments.", true); goto done;
                            }
                        FileHandler::archivePatient(*p);
                        std::string pName = p->getName();
                        gPatients.removeById(patId);
                        FileHandler::savePatients(gPatients);
                        setStatus("Patient [" + pName + "] discharged.");
                        screen = Screen::AdminMenu;
                    }
                    else if (screen == Screen::AdminRevenue) {
                        std::string dateS = formVal(0);
                        float total = FileHandler::calculateDailyRevenue(dateS.c_str());
                        output.clear();
                        output.addLine("=== Daily Revenue Report ===");
                        output.addLine("Date: " + dateS);
                        std::ostringstream os;
                        os << "Total Revenue: PKR " << total;
                        output.addLine(os.str());
                        setStatus("Revenue calculated.");
                    }
                done:;
                }
                else if (btnFormBack.clicked(mpos))
                {
                    if (screen == Screen::ViewAppts || screen == Screen::MedRecords ||
                        screen == Screen::ViewBills)
                        screen = Screen::PatientMenu;
                    else if (currentPatient) screen = Screen::PatientMenu;
                    else if (currentDoctor)  screen = Screen::DoctorMenu;
                    else                     screen = Screen::AdminMenu;
                    setStatus(""); output.clear();
                }

                // ── DOCTOR MENU ──
                else if (screen == Screen::DoctorMenu)
                {
                    if (docBtns[0].clicked(mpos)) {
                        screen = Screen::DocToday; output.clear();
                        const char* today = "12-05-2026";
                        output.addLine("=== Today's Schedule (" + std::string(today) + ") ===");
                        bool found = false;
                        for (int i = 0; i < gAppointments.size(); i++) {
                            if (gAppointments[i].getDoctorId() == currentDoctor->getId() &&
                                strcmp(gAppointments[i].getDate(), today) == 0) {
                                Patient* p = gPatients.findById(gAppointments[i].getPatientId());
                                std::ostringstream os;
                                os << "Appt#" << gAppointments[i].getId()
                                    << " | " << gAppointments[i].getSlot()
                                    << " | " << gAppointments[i].getStatus();
                                if (p) os << " | " << p->getName();
                                output.addLine(os.str()); found = true;
                            }
                        }
                        if (!found) output.addLine("No appointments for today.");
                    }
                    else if (docBtns[1].clicked(mpos)) {
                        screen = Screen::DocComplete;
                        setupForm({ {"Appointment ID to mark complete",false} });
                        output.clear();
                    }
                    else if (docBtns[2].clicked(mpos)) {
                        screen = Screen::DocNoShow;
                        setupForm({ {"Appointment ID to mark no-show",false} });
                        output.clear();
                    }
                    else if (docBtns[3].clicked(mpos)) {
                        screen = Screen::DocPrescribe;
                        setupForm({ {"Appointment ID (completed)",false},
                                   {"Medicines",false},{"Notes",false} });
                        output.clear();
                    }
                    else if (docBtns[4].clicked(mpos)) {
                        screen = Screen::DocHistory;
                        setupForm({ {"Patient ID",false} });
                        output.clear();
                    }
                    else if (docBtns[5].clicked(mpos)) {
                        currentDoctor = nullptr;
                        screen = Screen::Login;
                        loginId.value = loginPass.value = "";
                        setStatus("Logged out."); output.clear();
                    }
                }

                // ── ADMIN MENU ──
                else if (screen == Screen::AdminMenu)
                {
                    if (adminBtns[0].clicked(mpos)) {
                        screen = Screen::AdminAddDoc;
                        setupForm({ {"Name",false},{"Specialization",false},
                                   {"Contact (11 digits)",false},
                                   {"Password (min 6)",true},
                                   {"Fee (PKR)",false} });
                        output.clear();
                    }
                    else if (adminBtns[1].clicked(mpos)) {
                        screen = Screen::AdminRemoveDoc;
                        setupForm({ {"Doctor ID to remove",false} });
                        output.clear();
                        output.addLine("=== Doctor List ===");
                        for (int i = 0; i < gDoctors.size(); i++) {
                            std::ostringstream os;
                            os << "ID: " << gDoctors[i].getId()
                                << " | Dr. " << gDoctors[i].getName()
                                << " | " << gDoctors[i].getSpec();
                            output.addLine(os.str());
                        }
                    }
                    else if (adminBtns[2].clicked(mpos)) {
                        screen = Screen::AdminViewPatients; output.clear();
                        output.addLine("=== All Registered Patients ===");
                        for (int i = 0; i < gPatients.size(); i++) {
                            std::ostringstream os;
                            os << "ID: " << gPatients[i].getId()
                                << " | " << gPatients[i].getName()
                                << " | Age: " << gPatients[i].getAge()
                                << " | " << gPatients[i].getGender()
                                << " | Balance: PKR " << gPatients[i].getBalance();
                            output.addLine(os.str());
                        }
                    }
                    else if (adminBtns[3].clicked(mpos)) {
                        screen = Screen::AdminViewDoctors; output.clear();
                        output.addLine("=== All Doctors ===");
                        for (int i = 0; i < gDoctors.size(); i++) {
                            std::ostringstream os;
                            os << "ID: " << gDoctors[i].getId()
                                << " | Dr. " << gDoctors[i].getName()
                                << " | " << gDoctors[i].getSpec()
                                << " | Fee: PKR " << gDoctors[i].getFee();
                            output.addLine(os.str());
                        }
                    }
                    else if (adminBtns[4].clicked(mpos)) {
                        screen = Screen::AdminViewAppts; output.clear();
                        output.addLine("=== All Appointments ===");
                        for (int i = 0; i < gAppointments.size(); i++) {
                            Patient* p = gPatients.findById(gAppointments[i].getPatientId());
                            Doctor* d = gDoctors.findById(gAppointments[i].getDoctorId());
                            std::ostringstream os;
                            os << "Appt#" << gAppointments[i].getId()
                                << " | " << gAppointments[i].getDate()
                                << " " << gAppointments[i].getSlot()
                                << " | " << gAppointments[i].getStatus()
                                << " | Patient: " << (p ? p->getName() : "?")
                                << " | Dr. " << (d ? d->getName() : "?");
                            output.addLine(os.str());
                        }
                    }
                    else if (adminBtns[5].clicked(mpos)) {
                        screen = Screen::AdminUnpaidBills; output.clear();
                        output.addLine("=== Unpaid Bills ===");
                        for (int i = 0; i < gBills.size(); i++) {
                            if (strcmp(gBills[i].getStatus(), "unpaid") == 0) {
                                Patient* p = gPatients.findById(gBills[i].getPatientId());
                                std::ostringstream os;
                                os << "Bill#" << gBills[i].getId()
                                    << " | Patient: " << (p ? p->getName() : "?")
                                    << " | PKR " << gBills[i].getAmount()
                                    << " | " << gBills[i].getDate();
                                output.addLine(os.str());
                            }
                        }
                    }
                    else if (adminBtns[6].clicked(mpos)) {
                        screen = Screen::AdminDischarge;
                        setupForm({ {"Patient ID to discharge",false} });
                        output.clear();
                    }
                    else if (adminBtns[7].clicked(mpos)) {
                        screen = Screen::AdminRevenue;
                        setupForm({ {"Date (DD-MM-YYYY)",false} });
                        output.clear();
                    }
                    else if (adminBtns[8].clicked(mpos)) {
                        screen = Screen::AdminSecLog; output.clear();
                        output.addLine("=== Security Log ===");
                        std::ifstream f("security_log.txt");
                        if (!f.is_open()) output.addLine("No security events.");
                        else { std::string line; while (std::getline(f, line)) if (!line.empty()) output.addLine(line); }
                    }
                    else if (adminBtns[9].clicked(mpos)) {
                        screen = Screen::Login;
                        loginId.value = loginPass.value = "";
                        setStatus("Admin logged out."); output.clear();
                    }
                }
            } // mouse press end
        } // event loop end

        // ── HOVER UPDATES ─────────────────────────
        if (screen == Screen::Login) {
            btnPatientLogin.update(mouse); btnDoctorLogin.update(mouse);
            btnAdminLogin.update(mouse);   btnRegister.update(mouse);
            btnExit.update(mouse);
        }
        else if (screen == Screen::Register) {
            btnDoRegister.update(mouse); btnRegBack.update(mouse);
        }
        else if (screen == Screen::PatientMenu)
            for (auto& b : patBtns) b.update(mouse);
        else if (screen == Screen::DoctorMenu)
            for (auto& b : docBtns) b.update(mouse);
        else if (screen == Screen::AdminMenu)
            for (auto& b : adminBtns) b.update(mouse);
        else {
            btnFormSubmit.update(mouse); btnFormBack.update(mouse);
        }

        // ─────────────────────────────────────────
        //  DRAW
        // ─────────────────────────────────────────
        window.clear(C_BG);

        // Two-tone background: top half slightly warmer
        drawPanel(window, 0.f, 0.f, 1100.f, 360.f, { 255, 248, 248, 255 });
        drawPanel(window, 0.f, 360.f, 1100.f, 360.f, { 250, 242, 244, 255 });

        // Header bar — dark maroon
        drawPanel(window, 0.f, 0.f, 1100.f, 56.f, C_DARKPANEL);
        {
            // Maroon accent line under header
            sf::RectangleShape accent({ 1100.f, 3.f });
            accent.setPosition({ 0.f, 56.f });
            accent.setFillColor(C_ACCENT);
            window.draw(accent);
        }

        // Title in white (on dark maroon header)
        window.draw(makeText("MediCore Hospital Management System", 22,
            { 255, 248, 250, 255 }, 20.f, 15.f));

        std::string screenName;
        switch (screen) {
        case Screen::Login:             screenName = "Login"; break;
        case Screen::Register:          screenName = "Patient Registration"; break;
        case Screen::PatientMenu:
            if (currentPatient)
                screenName = "Patient Panel  |  " + std::string(currentPatient->getName()) +
                "  |  Balance: PKR " + std::to_string((int)currentPatient->getBalance());
            break;
        case Screen::DoctorMenu:
            if (currentDoctor)
                screenName = "Dr. " + std::string(currentDoctor->getName()) +
                "  |  " + std::string(currentDoctor->getSpec());
            break;
        case Screen::AdminMenu:         screenName = "Admin Control Panel"; break;
        case Screen::BookAppt:          screenName = "Book Appointment"; break;
        case Screen::CancelAppt:        screenName = "Cancel Appointment"; break;
        case Screen::ViewAppts:         screenName = "My Appointments"; break;
        case Screen::MedRecords:        screenName = "Medical Records"; break;
        case Screen::ViewBills:         screenName = "My Bills"; break;
        case Screen::PayBill:           screenName = "Pay Bill"; break;
        case Screen::TopUp:             screenName = "Top Up Balance"; break;
        case Screen::DocToday:          screenName = "Today's Appointments"; break;
        case Screen::DocComplete:       screenName = "Mark Complete"; break;
        case Screen::DocNoShow:         screenName = "Mark No-Show"; break;
        case Screen::DocPrescribe:      screenName = "Write Prescription"; break;
        case Screen::DocHistory:        screenName = "Patient History"; break;
        case Screen::AdminAddDoc:       screenName = "Add New Doctor"; break;
        case Screen::AdminRemoveDoc:    screenName = "Remove Doctor"; break;
        case Screen::AdminViewPatients: screenName = "All Patients"; break;
        case Screen::AdminViewDoctors:  screenName = "All Doctors"; break;
        case Screen::AdminViewAppts:    screenName = "All Appointments"; break;
        case Screen::AdminUnpaidBills:  screenName = "Unpaid Bills"; break;
        case Screen::AdminDischarge:    screenName = "Discharge Patient"; break;
        case Screen::AdminRevenue:      screenName = "Daily Revenue"; break;
        case Screen::AdminSecLog:       screenName = "Security Log"; break;
        }
        // Screen name in light rose on header
        window.draw(makeText(screenName, 15, { 255, 200, 210, 255 }, 740.f, 20.f));

        if (!statusMsg.empty()) {
            drawPanel(window, 0.f, 57.f, 1100.f, 28.f, { 245, 230, 233, 200 });
            window.draw(makeText(statusMsg, 13, statusCol, 16.f, 62.f));
        }

        // ── LOGIN ─────────────────────────────────
        if (screen == Screen::Login) {
            drawPanel(window, 290.f, 170.f, 520.f, 400.f, { 255, 245, 247, 255 });
            {
                // Maroon top border on login card
                sf::RectangleShape border({ 520.f, 3.f });
                border.setPosition({ 290.f, 170.f }); border.setFillColor(C_ACCENT);
                window.draw(border);
            }
            window.draw(makeText("Welcome Back", 28, C_ACCENT, 390.f, 185.f));
            window.draw(makeText("Hospital Management System", 14, C_GREY, 360.f, 222.f));
            window.draw(makeText("ID", 13, C_GREY, 350.f, 243.f));
            loginId.draw(window);
            window.draw(makeText("Password", 13, C_GREY, 350.f, 303.f));
            loginPass.draw(window);
            btnPatientLogin.draw(window); btnDoctorLogin.draw(window);
            btnAdminLogin.draw(window);   btnRegister.draw(window);
            btnExit.draw(window);
            if (locked) window.draw(makeText("LOCKED - Contact Administrator", 16, C_RED, 330.f, 560.f));
        }

        // ── REGISTER ──────────────────────────────
        else if (screen == Screen::Register) {
            drawPanel(window, 270.f, 110.f, 560.f, 340.f, { 255, 245, 247, 255 });
            window.draw(makeText("New Patient Registration", 22, C_ACCENT, 300.f, 120.f));
            window.draw(makeText("Full Name", 12, C_GREY, 300.f, 148.f));
            window.draw(makeText("Age", 12, C_GREY, 300.f, 203.f));
            window.draw(makeText("Gender (M/F)", 12, C_GREY, 560.f, 203.f));
            window.draw(makeText("Contact (11 digits)", 12, C_GREY, 300.f, 258.f));
            window.draw(makeText("Password (min 6)", 12, C_GREY, 300.f, 313.f));
            regName.draw(window); regAge.draw(window);    regGender.draw(window);
            regContact.draw(window); regPass.draw(window);
            btnDoRegister.draw(window); btnRegBack.draw(window);
        }

        // ── PATIENT/DOCTOR/ADMIN MENU ─────────────
        else if (screen == Screen::PatientMenu) {
            drawPanel(window, 0.f, 85.f, 1100.f, 110.f, { 245, 235, 237, 255 });
            for (auto& b : patBtns) b.draw(window);
        }
        else if (screen == Screen::DoctorMenu) {
            drawPanel(window, 0.f, 85.f, 1100.f, 110.f, { 245, 235, 237, 255 });
            for (auto& b : docBtns) b.draw(window);
        }
        else if (screen == Screen::AdminMenu) {
            drawPanel(window, 0.f, 85.f, 1100.f, 110.f, { 245, 235, 237, 255 });
            for (auto& b : adminBtns) b.draw(window);
        }

        // ── VIEW-ONLY screens ─────────────────────
        else if (screen == Screen::ViewAppts || screen == Screen::MedRecords ||
            screen == Screen::ViewBills || screen == Screen::DocToday ||
            screen == Screen::AdminViewPatients || screen == Screen::AdminViewDoctors ||
            screen == Screen::AdminViewAppts || screen == Screen::AdminUnpaidBills ||
            screen == Screen::AdminSecLog)
        {
            drawPanel(window, 0.f, 85.f, 1100.f, 50.f, { 245, 235, 237, 255 });
            window.draw(makeText("Scroll with mouse wheel  |  Press Back to return",
                13, C_GREY, 20.f, 98.f));
            output.draw(window);
            btnFormBack.draw(window);
        }

        // ── FORM screens ──────────────────────────
        else {
            // Left info panel
            output.x = 20.f; output.y = 180.f;
            output.w = 500.f; output.h = 460.f;
            output.bg.setSize({ output.w, output.h });
            output.bg.setPosition({ output.x, output.y });
            output.draw(window);
            output.w = 1060.f;
            output.bg.setSize({ output.w, output.h });

            // Right form panel
            drawPanel(window, 540.f, 130.f, 540.f, 500.f, { 255, 245, 247, 255 });
            {
                sf::RectangleShape border({ 540.f, 3.f });
                border.setPosition({ 540.f, 130.f }); border.setFillColor(C_ACCENT);
                window.draw(border);
            }
            window.draw(makeText("Enter Details", 18, C_ACCENT, 560.f, 138.f));

            for (int i = 0; i < (int)formFields.size(); i++) {
                formFields[i].box.setPosition({ 560.f, 170.f + i * 70.f });
                formFields[i].text.setPosition({ 570.f, 170.f + i * 70.f + 11.f });
                formFields[i].placeholder.setPosition({ 570.f, 170.f + i * 70.f + 11.f });
                window.draw(makeText(formLabels[i], 12, C_GREY, 560.f, 157.f + i * 70.f));
                formFields[i].draw(window);
            }

            btnFormSubmit.box.setPosition({ 560.f, 650.f });
            btnFormSubmit.label.setPosition({ 635.f, 668.f });
            btnFormBack.box.setPosition({ 730.f, 650.f });
            btnFormBack.label.setPosition({ 805.f, 668.f });
            btnFormSubmit.draw(window);
            btnFormBack.draw(window);
        }

        flushOutput();
        window.display();
    }

    std::cout.rdbuf(oldCout);
    return 0;
}
 