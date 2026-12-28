// ============================================================
//  ResQ - Emergency & Ambulance Management System (Qt Widgets)
//  Author: Hania Khalid (Reg. No: 260201077)
//  Screens: Splash, Login, Dashboard, New Emergency, Dispatch,
//           Active Incidents, Ambulance Fleet, Hospitals & Beds
//  Demo PIN for login: 1234
// ============================================================
#include <QApplication>
#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QTextEdit>
#include <QScrollArea>
#include <QTimer>
#include <QDateTime>
#include <QMessageBox>
#include <QButtonGroup>
#include <QRadioButton>
#include <QFrame>
#include <QVector>
#include <QString>
#include <algorithm>

// ---------- Colours from the design ----------
const QString NAVY = "#14284B";
const QString RED  = "#E5383B";
const QString BLUE = "#2D7FF9";
const QString BG   = "#F7F8FA";

// ---------- Data structures ----------
struct Incident {
    QString id, type, severity, location, caller, phone, notes;
    QString unit;      // assigned ambulance ("" if none)
    QString status;    // Waiting, Dispatched, En route, On scene, Transporting, At hospital, Closed
    int patients = 1;
    QString time;
};

struct Unit {
    QString name, type, crew, status;   // status: Available, En route, On scene, Transporting, Out of service
    int fuel, oxygen, eta;              // eta in minutes
};

struct Hospital {
    QString name, status, specialities; // status: Accepting, Busy, Diverting
    double km;
    int eta, freeBeds, totalBeds;
};

// The order a case moves through
const QStringList FLOW = {"Waiting", "Dispatched", "En route", "On scene",
                          "Transporting", "At hospital", "Closed"};

QString statusColor(const QString& s) {
    if (s == "Waiting" || s == "Out of service" || s == "Diverting" || s == "P1") return RED;
    if (s == "Available" || s == "Accepting" || s == "At hospital" || s == "P3")  return "#2E9E5B";
    if (s == "On scene" || s == "Busy" || s == "P2")                              return "#E8890C";
    if (s == "Transporting")                                                      return "#7A4FD6";
    return BLUE;   // Dispatched, En route
}

// ============================================================
class MainWindow : public QWidget {
public:
    enum Page { SPLASH, LOGIN, DASH, NEWEMG, DISPATCH, INCIDENTS, FLEET, HOSP };

    MainWindow() {
        setObjectName("root");
        setFixedSize(390, 800);
        setWindowTitle("ResQ Emergency & Ambulance");
        loadSampleData();

        auto main = new QVBoxLayout(this);
        main->setContentsMargins(0, 0, 0, 0);
        main->setSpacing(0);
        stack = new QStackedWidget;
        main->addWidget(stack);

        buildSplash();
        buildLogin();
        buildDashboard();
        buildNewEmergency();
        buildDispatch();
        buildIncidents();
        buildFleet();
        buildHospitals();
        buildTabBar();
        main->addWidget(tabBar);

        tabBar->hide();
        stack->setCurrentIndex(SPLASH);
        QTimer::singleShot(2000, this, [this] { goTo(LOGIN); });   // splash lasts 2 s
    }

private:
    // ----- data -----
    QVector<Incident> incidents;
    QVector<Unit> units;
    QVector<Hospital> hospitals;
    int nextId = 3191;
    int dispatchIdx = -1;               // which incident is being dispatched
    QString currentUser = "Ayesha", currentRole = "Dispatcher";
    QString pin;

    // ----- widgets -----
    QStackedWidget* stack;
    QWidget* tabBar;
    QVBoxLayout *dashBody, *dispBody, *incBody, *fleetBody, *hospBody;
    QLabel* pinLabel;
    QLineEdit *locEdit, *callerEdit, *phoneEdit;
    QComboBox* typeBox;
    QButtonGroup *sevGroup, *staffGroup, *unitGroup = nullptr;
    QSpinBox* patientsBox;
    QCheckBox *consciousChk, *breathingChk;
    QTextEdit* notesEdit;

    // ================= sample data =================
    void loadSampleData() {
        units = {
            {"AMB-07", "ALS", "Kamran, Sana",  "Available",      68, 80, 6},
            {"AMB-12", "BLS", "Zafar, Bilal",  "On scene",       55, 70, 9},
            {"AMB-03", "BLS", "Rashid, Hina",  "Transporting",   40, 60, 11},
            {"AMB-09", "BLS", "Noor, Imran",   "Out of service", 70, 25, 14},
            {"AMB-04", "ALS", "Asad, Maria",   "Available",      82, 90, 8}};
        hospitals = {
            {"City General Hospital",       "Accepting", "Trauma, Cardiac",  4.1,  9, 6, 20},
            {"Al-Shifa Medical Complex",    "Busy",      "Trauma, Burns",    5.6, 13, 1, 16},
            {"Jinnah Teaching Hospital",    "Diverting", "Trauma",           6.8, 15, 0, 24},
            {"Services Heart Institute",    "Accepting", "Cardiac",          7.2, 16, 4, 12}};
        incidents = {
            {"E-3187", "Fall / injury", "P3", "Thokar Niaz Baig", "Bilal", "0300-1111111", "", "", "Waiting", 1, "18:50"},
            {"E-3189", "Breathing", "P2", "Johar Town", "Sara", "0321-2222222", "", "AMB-03", "Transporting", 1, "18:41"},
            {"E-3190", "Cardiac", "P1", "Model Town", "Usman", "0333-3333333", "", "AMB-12", "On scene", 1, "18:30"}};
    }

    // ================= small helpers =================
    void clearLayout(QLayout* l) {
        while (QLayoutItem* it = l->takeAt(0)) {
            if (QWidget* w = it->widget()) { w->hide(); w->deleteLater(); }
            else if (QLayout* sub = it->layout()) clearLayout(sub);
            delete it;
        }
    }

    QLabel* label(const QString& text, const QString& style = "") {
        auto l = new QLabel(text);
        l->setWordWrap(true);
        if (!style.isEmpty()) l->setStyleSheet(style);
        return l;
    }

    QLabel* badge(const QString& text, const QString& colour) {
        auto l = new QLabel(text);
        l->setAlignment(Qt::AlignCenter);
        l->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
        l->setStyleSheet(QString("background:%1;color:white;border-radius:8px;padding:2px 8px;"
                                 "font-size:11px;font-weight:bold;").arg(colour));
        return l;
    }

    QPushButton* button(const QString& text, const QString& objName = "") {
        auto b = new QPushButton(text);
        if (!objName.isEmpty()) b->setObjectName(objName);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    }

    // A white rounded card; returns the layout to fill
    QFrame* card(QVBoxLayout** lay) {
        auto f = new QFrame;
        f->setObjectName("card");
        auto v = new QVBoxLayout(f);
        v->setContentsMargins(12, 10, 12, 10);
        v->setSpacing(6);
        *lay = v;
        return f;
    }

    // A page with a navy header and a scrolling body
    QWidget* makePage(const QString& title, QVBoxLayout** bodyOut) {
        auto page = new QWidget;
        auto v = new QVBoxLayout(page);
        v->setContentsMargins(0, 0, 0, 0);
        v->setSpacing(0);
        auto header = new QLabel(title);
        header->setObjectName("header");
        header->setFixedHeight(56);
        v->addWidget(header);
        auto scroll = new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto inner = new QWidget;
        inner->setObjectName("inner");
        auto body = new QVBoxLayout(inner);
        body->setContentsMargins(14, 14, 14, 14);
        body->setSpacing(10);
        scroll->setWidget(inner);
        v->addWidget(scroll);
        *bodyOut = body;
        return page;
    }

    // Move to a page (refresh it first so the data is current)
    void goTo(int page) {
        switch (page) {
            case DASH:      refreshDashboard(); break;
            case DISPATCH:  refreshDispatch();  break;
            case INCIDENTS: refreshIncidents(); break;
            case FLEET:     refreshFleet();     break;
            case HOSP:      refreshHospitals(); break;
        }
        stack->setCurrentIndex(page);
        tabBar->setVisible(page >= DASH);
    }

    // Keep the ambulance status in step with its incident
    void syncUnit(const Incident& inc) {
        for (auto& u : units) {
            if (u.name != inc.unit) continue;
            if (inc.status == "Dispatched" || inc.status == "En route") u.status = "En route";
            else if (inc.status == "On scene")     u.status = "On scene";
            else if (inc.status == "Transporting") u.status = "Transporting";
            else if (inc.status == "At hospital")  u.status = "Transporting";
            else if (inc.status == "Closed")       u.status = "Available";
        }
    }

    // ================= 1. Splash =================
    void buildSplash() {
        auto p = new QWidget;
        p->setObjectName("splash");
        auto v = new QVBoxLayout(p);
        v->addStretch();
        auto logo = new QLabel("+");
        logo->setAlignment(Qt::AlignCenter);
        logo->setFixedSize(90, 90);
        logo->setStyleSheet("background:white;color:" + RED + ";font-size:64px;font-weight:bold;border-radius:22px;");
        v->addWidget(logo, 0, Qt::AlignHCenter);
        auto t = new QLabel("ResQ");
        t->setAlignment(Qt::AlignCenter);
        t->setStyleSheet("color:white;font-size:42px;font-weight:bold;");
        v->addWidget(t);
        auto s = new QLabel("EMERGENCY & AMBULANCE");
        s->setAlignment(Qt::AlignCenter);
        s->setStyleSheet("color:" + RED + ";font-size:13px;font-weight:bold;letter-spacing:2px;");
        v->addWidget(s);
        auto m = new QLabel("Management System");
        m->setAlignment(Qt::AlignCenter);
        m->setStyleSheet("color:#C9D3E6;");
        v->addWidget(m);
        v->addStretch();
        auto c = new QLabel("Connecting to control room…");
        c->setAlignment(Qt::AlignCenter);
        c->setStyleSheet("color:#C9D3E6;");
        v->addWidget(c);
        auto ver = new QLabel("Version 1.0");
        ver->setAlignment(Qt::AlignCenter);
        ver->setStyleSheet("color:#8FA0BF;font-size:11px;");
        v->addWidget(ver);
        v->addSpacing(20);
        stack->addWidget(p);
    }

    // ================= 2. Login =================
    void updatePinLabel() {
        QString dots;
        for (int i = 0; i < 4; ++i) dots += (i < pin.size() ? "●  " : "○  ");
        pinLabel->setText(dots);
    }

    void buildLogin() {
        auto p = new QWidget;
        auto v = new QVBoxLayout(p);
        v->setContentsMargins(20, 24, 20, 16);
        v->setSpacing(10);
        v->addWidget(label("ResQ Emergency", "font-size:22px;font-weight:bold;color:" + NAVY));
        v->addWidget(label("Sign in to your account", "color:#667085;"));
        v->addWidget(label("Who's on duty?", "font-weight:bold;margin-top:8px;"));

        // staff picker
        struct Staff { QString name, role; };
        QVector<Staff> staff = {{"Ayesha", "Dispatcher"}, {"Kamran", "Driver"},
                                {"Sana", "Paramedic"}, {"Imran", "ER desk"}};
        staffGroup = new QButtonGroup(this);
        auto row = new QHBoxLayout;
        for (int i = 0; i < staff.size(); ++i) {
            auto b = button(staff[i].name + "\n" + staff[i].role, "staff");
            b->setCheckable(true);
            if (i == 0) b->setChecked(true);
            staffGroup->addButton(b, i);
            row->addWidget(b);
            connect(b, &QPushButton::clicked, this, [this, staff, i] {
                currentUser = staff[i].name;
                currentRole = staff[i].role;
            });
        }
        v->addLayout(row);

        v->addWidget(label("Enter 4-digit PIN  (demo PIN: 1234)", "color:#667085;margin-top:8px;"));
        pinLabel = new QLabel;
        pinLabel->setAlignment(Qt::AlignCenter);
        pinLabel->setStyleSheet("font-size:24px;color:" + NAVY + ";");
        v->addWidget(pinLabel);
        updatePinLabel();

        // keypad
        auto grid = new QGridLayout;
        QStringList keys = {"1","2","3","4","5","6","7","8","9","C","0","⌫"};
        for (int i = 0; i < keys.size(); ++i) {
            auto k = button(keys[i], "key");
            k->setFixedHeight(52);
            grid->addWidget(k, i / 3, i % 3);
            connect(k, &QPushButton::clicked, this, [this, keys, i] {
                QString key = keys[i];
                if (key == "C") pin.clear();
                else if (key == "⌫") pin.chop(1);
                else if (pin.size() < 4) pin += key;
                updatePinLabel();
            });
        }
        v->addLayout(grid);

        auto start = button("Start duty", "");
        start->setFixedHeight(48);
        v->addWidget(start);
        connect(start, &QPushButton::clicked, this, [this] {
            if (pin != "1234") {
                QMessageBox::warning(this, "Wrong PIN", "Incorrect PIN. The demo PIN is 1234.");
                pin.clear(); updatePinLabel();
                return;
            }
            pin.clear(); updatePinLabel();
            goTo(DASH);
        });
        v->addWidget(label("Works offline · actions sync when you're back online",
                           "color:#667085;font-size:11px;"), 0, Qt::AlignHCenter);
        v->addStretch();
        stack->addWidget(p);
    }

    // ================= 3. Dashboard =================
    void buildDashboard() {
        stack->addWidget(makePage("ResQ Control Room", &dashBody));
    }

    void refreshDashboard() {
        clearLayout(dashBody);
        int waiting = 0, active = 0;
        for (auto& i : incidents) { if (i.status == "Waiting") waiting++; if (i.status != "Closed") active++; }
        int freeUnits = 0, freeBeds = 0;
        for (auto& u : units) if (u.status == "Available") freeUnits++;
        for (auto& h : hospitals) freeBeds += h.freeBeds;

        dashBody->addWidget(label(currentUser + " (" + currentRole + ") · " +
                                  QDateTime::currentDateTime().toString("ddd, d MMM yyyy · hh:mm"),
                                  "color:#667085;"));

        // navy summary card
        auto sum = new QFrame;
        sum->setStyleSheet("background:" + NAVY + ";border-radius:14px;");
        auto sv = new QGridLayout(sum);
        auto big = [&](const QString& num, const QString& cap, int r, int c) {
            sv->addWidget(label(num, "color:white;font-size:24px;font-weight:bold;"), r * 2, c);
            sv->addWidget(label(cap, "color:#C9D3E6;font-size:11px;"), r * 2 + 1, c);
        };
        big(QString::number(incidents.size()), "Emergencies today", 0, 0);
        big("7m 42s", "Avg response", 0, 1);
        big(QString("%1 / %2").arg(freeUnits).arg(units.size()), "Units free", 1, 0);
        big(QString::number(freeBeds), "ER beds free", 1, 1);
        dashBody->addWidget(sum);

        // attention cards
        auto att = new QHBoxLayout;
        QVBoxLayout *l1, *l2;
        auto c1 = card(&l1); l1->addWidget(label("Waiting for unit", "color:#667085;"));
        l1->addWidget(label(QString::number(waiting) + " calls",
                            "font-size:18px;font-weight:bold;color:" + (waiting ? RED : NAVY)));
        auto c2 = card(&l2); l2->addWidget(label("Active cases", "color:#667085;"));
        l2->addWidget(label(QString::number(active), "font-size:18px;font-weight:bold;color:" + NAVY));
        att->addWidget(c1); att->addWidget(c2);
        dashBody->addLayout(att);

        // quick actions
        dashBody->addWidget(label("Quick actions", "font-weight:bold;"));
        auto qa = new QGridLayout;
        QVector<QPair<QString, int>> actions = {{"New call", NEWEMG}, {"Dispatch", DISPATCH},
                                                {"Incidents", INCIDENTS}, {"Fleet", FLEET},
                                                {"Hospitals", HOSP}};
        for (int i = 0; i < actions.size(); ++i) {
            auto b = button(actions[i].first, i == 0 ? "red" : "ghost");
            b->setFixedHeight(54);
            int target = actions[i].second;
            connect(b, &QPushButton::clicked, this, [this, target] {
                if (target == DISPATCH) {
                    dispatchIdx = -1;   // pick first waiting case automatically
                }
                goTo(target);
            });
            qa->addWidget(b, i / 3, i % 3);
        }
        dashBody->addLayout(qa);

        // needs attention
        dashBody->addWidget(label("Needs attention", "font-weight:bold;margin-top:6px;"));
        bool any = false;
        for (auto& i : incidents) if (i.status == "Waiting") {
            any = true;
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(i.id + " · " + i.type + " at " + i.location));
            r->addWidget(badge("WAITING", RED));
            l->addLayout(r);
            l->addWidget(label("No unit assigned", "color:#667085;"));
            dashBody->addWidget(c);
        }
        for (auto& u : units) if (u.oxygen < 30) {
            any = true;
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(u.name + " · Oxygen cylinder " + QString::number(u.oxygen) + "%"));
            r->addWidget(badge("LOW", "#E8890C"));
            l->addLayout(r);
            l->addWidget(label("Refill before next call", "color:#667085;"));
            dashBody->addWidget(c);
        }
        for (auto& h : hospitals) if (h.status == "Diverting") {
            any = true;
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(h.name + " · ER full"));
            r->addWidget(badge("DIVERTING", RED));
            l->addLayout(r);
            dashBody->addWidget(c);
        }
        if (!any) dashBody->addWidget(label("Nothing needs attention.", "color:#667085;"));

        // recent incidents
        dashBody->addWidget(label("Recent incidents", "font-weight:bold;margin-top:6px;"));
        int shown = 0;
        for (int k = incidents.size() - 1; k >= 0 && shown < 4; --k, ++shown) {
            auto& i = incidents[k];
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(i.id + " · " + i.type));
            r->addWidget(badge(i.status.toUpper(), statusColor(i.status)));
            l->addLayout(r);
            l->addWidget(label(i.location + " · " + i.time, "color:#667085;"));
            dashBody->addWidget(c);
        }
        dashBody->addStretch();
    }

    // ================= 4. New Emergency =================
    void buildNewEmergency() {
        QVBoxLayout* body;
        auto page = makePage("New Emergency", &body);

        body->addWidget(label("CALLER", "color:#667085;font-size:11px;font-weight:bold;"));
        phoneEdit = new QLineEdit; phoneEdit->setPlaceholderText("Phone e.g. 0300-1234567");
        callerEdit = new QLineEdit; callerEdit->setPlaceholderText("Caller name");
        body->addWidget(phoneEdit); body->addWidget(callerEdit);

        body->addWidget(label("LOCATION", "color:#667085;font-size:11px;font-weight:bold;"));
        locEdit = new QLineEdit; locEdit->setPlaceholderText("Area / road / landmark (required)");
        body->addWidget(locEdit);

        body->addWidget(label("WHAT HAPPENED", "color:#667085;font-size:11px;font-weight:bold;"));
        typeBox = new QComboBox;
        typeBox->addItems({"Road accident", "Cardiac", "Breathing", "Fire / burn",
                           "Pregnancy", "Fall / injury", "Poisoning", "Other"});
        body->addWidget(typeBox);

        body->addWidget(label("SEVERITY", "color:#667085;font-size:11px;font-weight:bold;"));
        auto sevRow = new QHBoxLayout;
        sevGroup = new QButtonGroup(this);
        QStringList sev = {"P1 Critical", "P2 Serious", "P3 Minor"};
        for (int i = 0; i < 3; ++i) {
            auto b = button(sev[i], "sev");
            b->setCheckable(true);
            if (i == 1) b->setChecked(true);
            sevGroup->addButton(b, i + 1);
            sevRow->addWidget(b);
        }
        body->addLayout(sevRow);

        auto pr = new QHBoxLayout;
        pr->addWidget(label("Patients"));
        patientsBox = new QSpinBox; patientsBox->setRange(1, 50);
        pr->addWidget(patientsBox);
        body->addLayout(pr);

        consciousChk = new QCheckBox("Patient is conscious"); consciousChk->setChecked(true);
        breathingChk = new QCheckBox("Breathing normally");   breathingChk->setChecked(true);
        body->addWidget(consciousChk);
        body->addWidget(breathingChk);

        body->addWidget(label("NOTES", "color:#667085;font-size:11px;font-weight:bold;"));
        notesEdit = new QTextEdit; notesEdit->setFixedHeight(70);
        body->addWidget(notesEdit);

        auto create = button("Create & find nearest ambulance", "red");
        create->setFixedHeight(50);
        body->addWidget(create);
        body->addStretch();

        connect(create, &QPushButton::clicked, this, [this] {
            if (locEdit->text().trimmed().isEmpty()) {
                QMessageBox::warning(this, "Location needed", "Please enter the location first.");
                return;
            }
            Incident inc;
            inc.id = "E-" + QString::number(nextId++);
            inc.type = typeBox->currentText();
            inc.severity = "P" + QString::number(sevGroup->checkedId());
            if (!breathingChk->isChecked() || !consciousChk->isChecked()) {
                inc.severity = "P1";    // not breathing / unconscious -> critical
                QMessageBox::information(this, "Severity raised",
                    "Patient is not conscious or not breathing normally.\nSeverity set to P1 Critical.");
            }
            inc.location = locEdit->text().trimmed();
            inc.caller = callerEdit->text().trimmed();
            inc.phone = phoneEdit->text().trimmed();
            inc.notes = notesEdit->toPlainText();
            inc.patients = patientsBox->value();
            inc.status = "Waiting";
            inc.time = QDateTime::currentDateTime().toString("hh:mm");
            incidents.append(inc);
            dispatchIdx = incidents.size() - 1;

            // reset form
            locEdit->clear(); callerEdit->clear(); phoneEdit->clear(); notesEdit->clear();
            patientsBox->setValue(1); consciousChk->setChecked(true); breathingChk->setChecked(true);
            goTo(DISPATCH);
        });
        stack->addWidget(page);
    }

    // ================= 5. Dispatch =================
    void buildDispatch() { stack->addWidget(makePage("Dispatch", &dispBody)); }

    void refreshDispatch() {
        clearLayout(dispBody);
        if (unitGroup) { delete unitGroup; unitGroup = nullptr; }

        // choose the incident: the selected one, else the first waiting one
        if (dispatchIdx < 0 || dispatchIdx >= incidents.size() || incidents[dispatchIdx].status != "Waiting") {
            dispatchIdx = -1;
            for (int i = 0; i < incidents.size(); ++i)
                if (incidents[i].status == "Waiting") { dispatchIdx = i; break; }
        }
        if (dispatchIdx < 0) {
            dispBody->addWidget(label("No incident is waiting for an ambulance.", "color:#667085;font-size:14px;"));
            auto b = button("Take a new call", "red");
            connect(b, &QPushButton::clicked, this, [this] { goTo(NEWEMG); });
            dispBody->addWidget(b);
            dispBody->addStretch();
            return;
        }

        const Incident& inc = incidents[dispatchIdx];
        QVBoxLayout* l; auto c = card(&l);
        auto r = new QHBoxLayout;
        r->addWidget(label(inc.id + " · " + inc.type, "font-weight:bold;"));
        r->addWidget(badge(inc.severity, statusColor(inc.severity)));
        l->addLayout(r);
        l->addWidget(label(inc.location + " · " + QString::number(inc.patients) + " patient(s)", "color:#667085;"));
        dispBody->addWidget(c);

        dispBody->addWidget(label("Nearest available units · by travel time", "font-weight:bold;"));

        // sort unit indexes by ETA
        QVector<int> order;
        for (int i = 0; i < units.size(); ++i) order.append(i);
        std::sort(order.begin(), order.end(), [this](int a, int b) { return units[a].eta < units[b].eta; });

        // recommended = fastest available (ALS preferred for P1)
        int recommended = -1;
        for (int idx : order) {
            if (units[idx].status != "Available") continue;
            if (inc.severity == "P1" && units[idx].type != "ALS") continue;
            recommended = idx; break;
        }
        if (recommended < 0)
            for (int idx : order) if (units[idx].status == "Available") { recommended = idx; break; }

        unitGroup = new QButtonGroup(this);
        for (int idx : order) {
            auto& u = units[idx];
            QVBoxLayout* ul; auto uc = card(&ul);
            auto rb = new QRadioButton(QString("%1 · %2 · ETA %3 min").arg(u.name, u.type).arg(u.eta));
            rb->setStyleSheet("font-weight:bold;");
            rb->setEnabled(u.status == "Available");
            if (idx == recommended) rb->setChecked(true);
            unitGroup->addButton(rb, idx);
            auto ur = new QHBoxLayout;
            ur->addWidget(rb);
            if (idx == recommended) ur->addWidget(badge("RECOMMENDED", BLUE));
            ur->addWidget(badge(u.status.toUpper(), statusColor(u.status)));
            ul->addLayout(ur);
            ul->addWidget(label("Crew: " + u.crew, "color:#667085;"));
            dispBody->addWidget(uc);
        }

        auto go = button(recommended >= 0 ? "Dispatch " + units[recommended].name + " · ETA " +
                                            QString::number(units[recommended].eta) + " min"
                                          : "Dispatch selected unit", "red");
        go->setFixedHeight(50);
        dispBody->addWidget(go);
        connect(go, &QPushButton::clicked, this, [this] {
            int u = unitGroup ? unitGroup->checkedId() : -1;
            if (u < 0) { QMessageBox::warning(this, "No unit", "Select an available ambulance first."); return; }
            Incident& i = incidents[dispatchIdx];
            i.unit = units[u].name;
            i.status = "Dispatched";
            syncUnit(i);
            QMessageBox::information(this, "Dispatched",
                i.unit + " is on its way to " + i.location + ".\nCrew has been alerted.");
            dispatchIdx = -1;
            goTo(INCIDENTS);
        });
        dispBody->addStretch();
    }

    // ================= 6. Active Incidents =================
    void buildIncidents() { stack->addWidget(makePage("Incidents", &incBody)); }

    void refreshIncidents() {
        clearLayout(incBody);
        int active = 0;
        for (auto& i : incidents) if (i.status != "Closed") active++;
        incBody->addWidget(label("Active emergencies · " + QString::number(active), "font-weight:bold;font-size:15px;"));

        // waiting incidents first
        QVector<int> order;
        for (int k = 0; k < incidents.size(); ++k) if (incidents[k].status == "Waiting") order.append(k);
        for (int k = 0; k < incidents.size(); ++k)
            if (incidents[k].status != "Waiting" && incidents[k].status != "Closed") order.append(k);

        if (order.isEmpty()) incBody->addWidget(label("No active incidents.", "color:#667085;"));

        for (int k : order) {
            auto& inc = incidents[k];
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(inc.id + " · " + inc.type, "font-weight:bold;"));
            r->addWidget(badge(inc.severity, statusColor(inc.severity)));
            l->addLayout(r);
            l->addWidget(label(inc.location + " · " + inc.time +
                               (inc.unit.isEmpty() ? " · No unit assigned" : " · " + inc.unit), "color:#667085;"));
            l->addWidget(badge(inc.status.toUpper(), statusColor(inc.status)));

            // progress line: Dispatched -> At hospital
            int step = FLOW.indexOf(inc.status);      // 0..5
            QString prog;
            for (int s = 1; s <= 5; ++s) prog += (s <= step ? "● " : "○ ");
            l->addWidget(label(prog + "  Dispatched › En route › On scene › Transporting › At hospital",
                               "color:" + NAVY + ";font-size:11px;"));

            if (inc.status == "Waiting") {
                auto b = button("Dispatch ambulance", "red");
                connect(b, &QPushButton::clicked, this, [this, k] { dispatchIdx = k; goTo(DISPATCH); });
                l->addWidget(b);
            } else {
                QString next = FLOW[step + 1];
                auto b = button(next == "Closed" ? "Close case" : "Mark: " + next);
                connect(b, &QPushButton::clicked, this, [this, k] {
                    Incident& i = incidents[k];
                    i.status = FLOW[FLOW.indexOf(i.status) + 1];
                    syncUnit(i);
                    refreshIncidents();
                });
                l->addWidget(b);
            }
            incBody->addWidget(c);
        }
        incBody->addStretch();
    }

    // ================= 7. Ambulance Fleet =================
    void buildFleet() { stack->addWidget(makePage("Ambulances", &fleetBody)); }

    void refreshFleet() {
        clearLayout(fleetBody);
        int a = 0, m = 0, o = 0;
        for (auto& u : units) {
            if (u.status == "Available") a++;
            else if (u.status == "Out of service") o++;
            else m++;
        }
        auto sum = new QHBoxLayout;
        auto stat = [&](int n, const QString& cap, const QString& colour) {
            QVBoxLayout* l; auto c = card(&l);
            l->addWidget(label(QString::number(n), "font-size:22px;font-weight:bold;color:" + colour));
            l->addWidget(label(cap, "color:#667085;"));
            sum->addWidget(c);
        };
        stat(a, "Available", "#2E9E5B"); stat(m, "On mission", BLUE); stat(o, "Out of service", RED);
        fleetBody->addLayout(sum);

        for (int idx = 0; idx < units.size(); ++idx) {
            auto& u = units[idx];
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(u.name + " · " + u.type, "font-weight:bold;font-size:14px;"));
            r->addWidget(badge(u.status.toUpper(), statusColor(u.status)));
            l->addLayout(r);
            l->addWidget(label("Crew: " + u.crew, "color:#667085;"));
            l->addWidget(label(QString("Fuel %1%   ·   Oxygen %2%%3").arg(u.fuel).arg(u.oxygen)
                               .arg(u.oxygen < 30 ? "  (LOW - refill needed)" : ""),
                               u.oxygen < 30 ? "color:" + RED + ";" : ""));
            if (u.status == "Available" || u.status == "Out of service") {
                auto b = button(u.status == "Available" ? "Put out of service" : "Return to service", "ghost");
                connect(b, &QPushButton::clicked, this, [this, idx] {
                    auto& un = units[idx];
                    if (un.status == "Available") un.status = "Out of service";
                    else if (un.oxygen < 30) {
                        QMessageBox::warning(this, "Cannot return", "Oxygen is low. Refill the cylinder first.");
                        return;
                    } else un.status = "Available";
                    refreshFleet();
                });
                l->addWidget(b);
            }
            fleetBody->addWidget(c);
        }
        fleetBody->addStretch();
    }

    // ================= 8. Hospitals & Beds =================
    void buildHospitals() { stack->addWidget(makePage("Hospitals", &hospBody)); }

    void refreshHospitals() {
        clearLayout(hospBody);
        hospBody->addWidget(label("Live ER capacity", "color:#667085;"));
        for (auto& h : hospitals) {
            QVBoxLayout* l; auto c = card(&l);
            auto r = new QHBoxLayout;
            r->addWidget(label(h.name, "font-weight:bold;"));
            r->addWidget(badge(h.status.toUpper(), statusColor(h.status)));
            l->addLayout(r);
            l->addWidget(label(QString("%1 km · ETA %2 min").arg(h.km).arg(h.eta), "color:#667085;"));
            l->addWidget(label(QString("ER beds free %1 / %2").arg(h.freeBeds).arg(h.totalBeds),
                               "font-weight:bold;color:" + NAVY));
            l->addWidget(label("Specialities: " + h.specialities, "color:#667085;"));

            QString hname = h.name;
            auto b = button("Select & send pre-alert", "ghost");
            b->setEnabled(h.status != "Diverting");
            connect(b, &QPushButton::clicked, this, [this, hname] {
                QString summary = "No active case selected.";
                for (int k = incidents.size() - 1; k >= 0; --k)
                    if (incidents[k].status != "Closed" && incidents[k].status != "Waiting") {
                        auto& i = incidents[k];
                        summary = QString("%1 · %2 (%3)\nLocation: %4\nAmbulance: %5")
                                  .arg(i.id, i.type, i.severity, i.location, i.unit);
                        break;
                    }
                QMessageBox::information(this, "Pre-alert sent to " + hname,
                                         "PRE-ALERT\n\n" + summary);
            });
            l->addWidget(b);
            hospBody->addWidget(c);
        }
        hospBody->addStretch();
    }

    // ================= Bottom tab bar =================
    void buildTabBar() {
        tabBar = new QWidget;
        tabBar->setObjectName("tabbar");
        tabBar->setFixedHeight(64);
        auto h = new QHBoxLayout(tabBar);
        h->setContentsMargins(4, 4, 4, 4);
        struct Tab { QString text; int page; };
        QVector<Tab> tabs = {{"Home", DASH}, {"Incidents", INCIDENTS}, {"+ New", NEWEMG},
                             {"Fleet", FLEET}, {"Hospitals", HOSP}};
        for (auto& t : tabs) {
            auto b = button(t.text, t.page == NEWEMG ? "newbtn" : "tab");
            int page = t.page;
            connect(b, &QPushButton::clicked, this, [this, page] {
                if (page == DISPATCH) dispatchIdx = -1;
                goTo(page);
            });
            h->addWidget(b);
        }
    }
};

// ============================================================
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(R"(
        QWidget#root, QWidget#inner, QScrollArea { background:#F7F8FA; }
        QWidget { font-size:13px; color:#181A20; }
        QWidget#splash { background:#14284B; }
        QLabel#header { background:#14284B; color:white; font-size:18px; font-weight:bold; padding-left:16px; }
        QFrame#card { background:white; border:1px solid #E3E6EC; border-radius:12px; }
        QFrame#card QLabel { border:none; background:transparent; }
        QPushButton { background:#2D7FF9; color:white; border:none; border-radius:10px; padding:8px; font-weight:bold; }
        QPushButton:hover { background:#1F6BE0; }
        QPushButton:disabled { background:#B8C0CC; }
        QPushButton#red { background:#E5383B; }
        QPushButton#red:hover { background:#C92C2F; }
        QPushButton#ghost { background:#EAF1FF; color:#2D7FF9; }
        QPushButton#key { background:white; color:#14284B; border:1px solid #D5DAE3; font-size:18px; }
        QPushButton#staff { background:white; color:#14284B; border:2px solid #D5DAE3; font-size:11px; }
        QPushButton#staff:checked { border:2px solid #2D7FF9; background:#EAF1FF; }
        QPushButton#sev { background:white; color:#14284B; border:2px solid #D5DAE3; }
        QPushButton#sev:checked { background:#14284B; color:white; border:2px solid #14284B; }
        QWidget#tabbar { background:white; border-top:1px solid #E3E6EC; }
        QPushButton#tab { background:white; color:#14284B; border-radius:0; font-size:11px; }
        QPushButton#tab:hover { background:#EEF2F8; }
        QPushButton#newbtn { background:#E5383B; color:white; border-radius:22px; font-size:12px; }
        QLineEdit, QComboBox, QSpinBox, QTextEdit { background:white; border:1px solid #CBD2DD; border-radius:8px; padding:6px; }
    )");
    MainWindow w;
    w.show();
    return app.exec();
}
