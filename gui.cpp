#include <QApplication>
#include <QCheckBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPaintEvent>
#include <QPainterPath>
#include <QPainter>
#include <QStyle>
#include <QStyleOptionButton>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <QInputDialog> // NEW
#include <QLineEdit>    // NEW

#include <functional>

#include "Infinity_Game.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Numerical_AI.h"
#include "PyramidTicTacToe.h"
#include "TicTacToe.h"

// NEW: headers of the 4 new games
// (If a header name is different in your folder, change it here only)
#include "5x5Tic-Tac-Toe.h"
#include "Memory_Game.h"
#include "WordTic-Tac-Toe.h"
#include "XO_Game.h"

// Diamond and Misere games
#include "Diamond_Game.h"
#include "Misere_Game.h"

// SUS and Four In A Row
#include "SUS_Game.h"
#include "FourInRow.h"

// NEW: added FIVE, WORD, XO, MEMORY at the end (the first four keep their order)
enum GameKind { NUMERICAL, PYRAMID, FOUR, INFINITE_XO, FIVE, WORD, XO, MEMORY, DIAMOND, MISERE,
                SUS_G, FOUR_IN_ROW };
const char *TITLES[] = {"Numerical Tic-Tac-Toe",
                        "Pyramid Tic-Tac-Toe",
                        "4x4 Tic-Tac-Toe",
                        "Infinity Tic-Tac-Toe",
                        "5x5 Tic-Tac-Toe", // NEW
                        "Word Tic-Tac-Toe", // NEW
                        "XO Game",          // NEW
                        "Memory XO",        // NEW
                        "Diamond Tic-Tac-Toe",
                        "Misere Tic-Tac-Toe",
                        "SUS Game",
                        "Four In A Row"};
const int GAME_COUNT = 12;

// The icons are drawn in code, so no image files are needed
QIcon makeIcon(int kind)
{
    QPixmap pix(64, 64);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#111111"));
    p.drawEllipse(0, 0, 64, 64);
    p.setPen(QPen(QColor("#d4af37"), 2));
    p.setBrush(Qt::NoBrush);

    if (kind == PYRAMID) {
        p.drawRect(28, 18, 8, 8);
        for (int i = 0; i < 3; i++)
            p.drawRect(20 + 8 * i, 28, 8, 8);
        for (int i = 0; i < 5; i++)
            p.drawRect(12 + 8 * i, 38, 8, 8);
    } else if (kind == FOUR) {
        for (int i = 0; i <= 4; i++) {
            p.drawLine(14, 14 + 9 * i, 50, 14 + 9 * i);
            p.drawLine(14 + 9 * i, 14, 14 + 9 * i, 50);
        }
    } else if (kind == FIVE) { // NEW: 5x5 grid icon
        for (int i = 0; i <= 5; i++) {
            p.drawLine(14, 14 + 7 * i, 49, 14 + 7 * i);
            p.drawLine(14 + 7 * i, 14, 14 + 7 * i, 49);
        }
    } else if (kind == WORD || kind == XO || kind == MEMORY) { // NEW: text icons
        QString label = kind == WORD ? "Aa" : (kind == XO ? "XO" : "?");
        QFont f = p.font();
        f.setBold(true);
        f.setPixelSize(kind == MEMORY ? 40 : 26);
        p.setFont(f);
        p.drawText(pix.rect(), Qt::AlignCenter, label);
    } else if (kind == DIAMOND) { // diamond shaped grid icon
        for (int r = 0; r < 5; r++)
            for (int c = 0; c < 5; c++)
                if (qAbs(r - 2) + qAbs(c - 2) <= 2)
                    p.drawRect(12 + 8 * c, 12 + 8 * r, 8, 8);
    } else if (kind == MISERE) { // crossed out XO: making a line loses
        QFont f = p.font();
        f.setBold(true);
        f.setPixelSize(26);
        p.setFont(f);
        p.drawText(pix.rect(), Qt::AlignCenter, "XO");
        p.drawLine(14, 50, 50, 14);
    } else if (kind == SUS_G) {
        QFont f = p.font();
        f.setBold(true);
        f.setPixelSize(24);
        p.setFont(f);
        p.drawText(pix.rect(), Qt::AlignCenter, "SUS");
    } else if (kind == FOUR_IN_ROW) {
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 5; c++)
                p.drawEllipse(12 + 8 * c, 16 + 8 * r, 7, 7);
    } else {
        QFont f = p.font();
        f.setBold(true);
        f.setPixelSize(kind == NUMERICAL ? 30 : 46);
        p.setFont(f);
        p.drawText(pix.rect(),
                   Qt::AlignCenter,
                   kind == NUMERICAL ? QString("15") : QString(QChar(0x221E)));
    }
    return QIcon(pix);
}

// Check box that draws a black tick inside the box when it is checked
class TickCheckBox : public QCheckBox
{
public:
    using QCheckBox::QCheckBox;

protected:
    void paintEvent(QPaintEvent *e) override
    {
        QCheckBox::paintEvent(e);
        if (!isChecked())
            return;

        QStyleOptionButton opt;
        initStyleOption(&opt);
        QRectF r = style()->subElementRect(QStyle::SE_CheckBoxIndicator, &opt, this);

        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QPen pen(QColor("#000000"), 3);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        p.setPen(pen);

        QPainterPath tick;
        tick.moveTo(r.left() + r.width() * 0.22, r.top() + r.height() * 0.55);
        tick.lineTo(r.left() + r.width() * 0.42, r.top() + r.height() * 0.76);
        tick.lineTo(r.left() + r.width() * 0.80, r.top() + r.height() * 0.28);
        p.drawPath(tick);
    }
};

class MainWindow : public QWidget
{
    QStackedWidget *pages = new QStackedWidget;
    TickCheckBox *vsComputer = new TickCheckBox("Play against AI");
    QLabel *title = new QLabel;
    QLabel *status = new QLabel;
    QGridLayout *grid = new QGridLayout;
    QHBoxLayout *numbers = new QHBoxLayout;
    std::vector<QPushButton *> cells, digits;

    GameKind kind = NUMERICAL;
    // Numerical uses int, the other games use char
    std::shared_ptr<bgf::Board<int>> numBoard;
    std::shared_ptr<bgf::Board<char>> charBoard;
    std::unique_ptr<bgf::GameEngine<int>> numEngine;
    std::unique_ptr<bgf::GameEngine<char>> charEngine;

    int chosenDigit = 0;
    int fromRow = -1, fromCol = -1;
    int gameId = 0; // cancels a pending computer move when a game restarts
    bool thinking = false;
    bool noMoves = false;

public:
    MainWindow()
    {
        setWindowTitle("Board Games");
        resize(620, 900); // taller to fit 12 buttons
        (new QVBoxLayout(this))->addWidget(pages);
        pages->addWidget(makeMenu());
        pages->addWidget(makeGamePage());
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        // bright pearl base, almost white with a hint of warm cream
        QLinearGradient base(0, 0, 0, height());
        base.setColorAt(0.0, QColor("#ffffff"));
        base.setColorAt(0.6, QColor("#fffaf0"));
        base.setColorAt(1.0, QColor("#fdf1cf"));
        p.fillRect(rect(), base);

        // very faint golden diamond lattice
        p.setPen(QPen(QColor(212, 175, 55, 28), 1));
        const int step = 44;
        for (int x = -height(); x < width(); x += step) {
            p.drawLine(x, 0, x + height(), height());
            p.drawLine(x + height(), 0, x, height());
        }

        // soft golden glows in two opposite corners
        QRadialGradient g1(0, 0, width() * 0.8);
        g1.setColorAt(0.0, QColor(255, 210, 80, 120));
        g1.setColorAt(1.0, QColor(255, 210, 80, 0));
        p.fillRect(rect(), g1);

        QRadialGradient g2(width(), height(), width() * 0.8);
        g2.setColorAt(0.0, QColor(255, 210, 80, 120));
        g2.setColorAt(1.0, QColor(255, 210, 80, 0));
        p.fillRect(rect(), g2);

        // double golden frame
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor("#c9a227"), 2));
        p.drawRoundedRect(rect().adjusted(8, 8, -8, -8), 14, 14);
        p.setPen(QPen(QColor(201, 162, 39, 110), 1));
        p.drawRoundedRect(rect().adjusted(14, 14, -14, -14), 10, 10);

        // small golden diamonds on the frame corners
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#c9a227"));
        const QPointF corners[4] = {QPointF(8, 8), QPointF(width() - 8, 8),
                                    QPointF(8, height() - 8),
                                    QPointF(width() - 8, height() - 8)};
        for (const QPointF &c : corners) {
            QPolygonF d;
            d << QPointF(c.x(), c.y() - 7) << QPointF(c.x() + 7, c.y())
              << QPointF(c.x(), c.y() + 7) << QPointF(c.x() - 7, c.y());
            p.drawPolygon(d);
        }
    }

private:
    QWidget *makeMenu()
    {
        auto page = new QWidget;
        auto layout = new QVBoxLayout(page);
        auto header = new QLabel("Board Games");
        header->setObjectName("header");
        header->setAlignment(Qt::AlignCenter);
        layout->addStretch();
        layout->addWidget(header);
        for (int i = 0; i < GAME_COUNT; i++) {
            auto button = new QPushButton(QString("  ") + TITLES[i]);
            button->setIcon(makeIcon(i));
            button->setIconSize(QSize(44, 44));
            button->setMinimumHeight(52);
            connect(button, &QPushButton::clicked, this, [this, i] { startGame(GameKind(i)); });
            layout->addWidget(button);
        }
        layout->addWidget(vsComputer, 0, Qt::AlignCenter);
        layout->addStretch();
        return page;
    }

    QWidget *makeGamePage()
    {
        auto page = new QWidget;
        auto layout = new QVBoxLayout(page);
        title->setObjectName("header");
        title->setAlignment(Qt::AlignCenter);
        status->setAlignment(Qt::AlignCenter);
        auto back = new QPushButton("Menu");
        auto again = new QPushButton("New game");
        connect(back, &QPushButton::clicked, this, [this] {
            gameId++;
            pages->setCurrentIndex(0);
        });
        connect(again, &QPushButton::clicked, this, [this] { startGame(kind); });
        auto bottom = new QHBoxLayout;
        bottom->addWidget(back);
        bottom->addWidget(again);

        layout->addWidget(title);
        layout->addWidget(status);
        layout->addStretch();
        layout->addLayout(grid);
        layout->addLayout(numbers);
        layout->addStretch();
        layout->addLayout(bottom);
        return page;
    }

    template<typename T>
    std::array<std::shared_ptr<bgf::Player<T>>, 2> makePlayers(
        T first, T second, std::shared_ptr<bgf::Player<T>> computer)
    {
        auto p1 = std::make_shared<bgf::Player<T>>("Player 1", first, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<T>> p2 = computer;
        if (!vsComputer->isChecked())
            p2 = std::make_shared<bgf::Player<T>>("Player 2", second, bgf::PlayerType::HUMAN);
        return {p1, p2};
    }

    void startGame(GameKind k)
    {
        kind = k;
        gameId++;
        chosenDigit = 0;
        fromRow = fromCol = -1;
        thinking = noMoves = false;
        numEngine.reset();
        charEngine.reset();
        numBoard.reset();
        charBoard.reset();

        if (k == NUMERICAL) {
            numBoard = std::make_shared<::NumericalBoard>();
            auto players = makePlayers<int>(1, 2, std::make_shared<NumericalAIPlayer>("AI", 2));
            numEngine = std::make_unique<bgf::GameEngine<int>>(numBoard, players);
        } else {
            std::shared_ptr<bgf::Player<char>> computer;
            if (k == PYRAMID) {
                charBoard = std::make_shared<Pyramid_Tic_Tac_Toe_Board>();
                computer = std::make_shared<Pyramid_Tic_Tac_Toe_MinimaxPlayer>("AI", 'O');
            } else if (k == FOUR) {
                charBoard = std::make_shared<Tic_Tac_ToeBoard>();
                computer = std::make_shared<Tic_Tac_ToeMinimaxPlayer>("AI", 'O');
            } else if (k == INFINITE_XO) {
                charBoard = std::make_shared<InfinityBoard>();
                computer = std::make_shared<bgf::RandomPlayer<char>>("AI", 'O');
            } else if (k == FIVE) {
                charBoard = std::make_shared<Tic_Tac_Toe>();
                computer = std::make_shared<Tic_Tac_Toe_AI>("AI", 'O');
            } else if (k == WORD) {
                charBoard = std::make_shared<Word_Tic_Tac_Toe>();
                computer = std::make_shared<Word_Tic_Tac_Toe_AI>("AI");
            } else if (k == XO) {
                charBoard = std::make_shared<XOBoard>();
                computer = std::make_shared<XOMinimaxPlayer>("AI", 'O');
            } else if (k == DIAMOND) {
                charBoard = std::make_shared<DiamondBoard>();
                computer = std::make_shared<DiamondMinimaxPlayer>("AI", 'O');
            } else if (k == MISERE) {
                charBoard = std::make_shared<MisereBoard>();
                computer = std::make_shared<MisereMinimaxPlayer>("AI", 'O');
            } else if (k == SUS_G) {
                charBoard = std::make_shared<SUSBoard>();
                computer = std::make_shared<SUSSmartPlayer>("AI", 'U');
            } else if (k == FOUR_IN_ROW) {
                charBoard = std::make_shared<FourInARowBoard>();
                computer = std::make_shared<FourInARowSmartPlayer>("AI", 'O');
            } else { // MEMORY
                charBoard = std::make_shared<MemoryBoard>();
                computer = std::make_shared<bgf::RandomPlayer<char>>("AI", 'O');
            }

            // Word Tic-Tac-Toe players have no fixed symbol (they type a letter)
            // SUS players have fixed letters S and U
            char s1 = 'X';
            char s2 = 'O';
            if (k == WORD) { s1 = ' '; s2 = ' '; }
            if (k == SUS_G) { s1 = 'S'; s2 = 'U'; }
            auto players = makePlayers<char>(s1, s2, computer);
            charEngine = std::make_unique<bgf::GameEngine<char>>(charBoard, players);
        }

        for (auto *w : cells)
            delete w;
        for (auto *w : digits)
            delete w;
        cells.clear();
        digits.clear();

        int rows = numBoard ? numBoard->get_rows() : charBoard->get_rows();
        int cols = numBoard ? numBoard->get_columns() : charBoard->get_columns();
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++) {
                auto cell = new QPushButton;
                cell->setObjectName("cell");
                int size = (k == DIAMOND || k == FOUR_IN_ROW) ? 70 : 95; // 7 columns need smaller cells
                cell->setFixedSize(size, size);
                cells.push_back(cell);
                grid->addWidget(cell, r, c);
                if (charBoard && charBoard->get_cell(r, c) == '#')
                    cell->hide();
                // Diamond board marks the cells outside the diamond with '.'
                if (k == DIAMOND && charBoard->get_cell(r, c) == '.')
                    cell->hide();
                connect(cell, &QPushButton::clicked, this, [this, r, c] { cellClicked(r, c); });
            }
        grid->setAlignment(Qt::AlignCenter);

        if (k == NUMERICAL)
            for (int d = 1; d <= 9; d++) {
                auto button = new QPushButton(QString::number(d));
                button->setCheckable(true);
                digits.push_back(button);
                numbers->addWidget(button);
                connect(button, &QPushButton::clicked, this, [this, d] {
                    chosenDigit = d;
                    refresh();
                });
            }

        title->setText(TITLES[k]);
        pages->setCurrentIndex(1);
        refresh();
    }

    bool running() const
    {
        auto s = numEngine ? numEngine->get_status() : charEngine->get_status();
        return s == bgf::GameStatus::IN_PROGRESS;
    }
    bool computerTurn() const
    {
        auto type = numEngine ? numEngine->get_current_player().get_type()
                              : charEngine->get_current_player().get_type();
        return type != bgf::PlayerType::HUMAN;
    }

    void cellClicked(int r, int c)
    {
        if (!running() || thinking || computerTurn())
            return;
        bool moved = false;

        if (kind == NUMERICAL) {
            if (chosenDigit)
                moved = numEngine->submit_move(bgf::Move<int>(r, c, chosenDigit));
            if (moved)
                chosenDigit = 0;
        } else if (kind == WORD) { // Word Tic-Tac-Toe asks for a letter
            if (charBoard->get_cell(r, c) != ' ')
                return;
            bool ok = false;
            QString s = QInputDialog::getText(this,
                                              "Word Tic-Tac-Toe",
                                              "Enter a letter (A-Z):",
                                              QLineEdit::Normal,
                                              "",
                                              &ok)
                            .trimmed()
                            .toUpper();
            if (ok && s.size() == 1 && s[0] >= 'A' && s[0] <= 'Z')
                moved = charEngine->submit_move(bgf::Move<char>(r, c, s[0].toLatin1()));
        } else if (kind == FOUR_IN_ROW) { // only the column matters (x = 0)
            char me = charEngine->get_current_player().get_symbol();
            moved = charEngine->submit_move(bgf::Move<char>(0, c, me));
        } else {
            char me = charEngine->get_current_player().get_symbol();
            if (kind != FOUR) {
                moved = charEngine->submit_move(bgf::Move<char>(r, c, me));
            } else if (charBoard->get_cell(r, c) == me) { // pick a token
                fromRow = r;
                fromCol = c;
            } else if (fromRow >= 0) { // then pick where it goes
                moved = charEngine->submit_move(bgf::Move<char>(r, c, me, fromRow, fromCol));
                if (moved)
                    fromRow = fromCol = -1;
            }
        }

        thinking = moved && running() && computerTurn();
        refresh();
        if (!thinking)
            return;

        int id = gameId;
        QTimer::singleShot(400, this, [this, id] {
            if (id != gameId)
                return;
            noMoves = !(numEngine ? numEngine->step_ai() : charEngine->step_ai());
            thinking = false;
            refresh();
        });
    }

    void refresh()
    {
        // Memory XO hides the marks while the game is running
        std::vector<std::vector<char>> shown;
        if (charBoard)
            shown = (kind == MEMORY && running()) ? charBoard->get_display_matrix()
                                                  : charBoard->get_board_matrix();

        for (int i = 0; i < int(cells.size()); i++) {
            int cols = numBoard ? numBoard->get_columns() : charBoard->get_columns();
            int r = i / cols, c = i % cols;
            QString text;
            if (numBoard) {
                if (numBoard->get_cell(r, c) != 0)
                    text = QString::number(numBoard->get_cell(r, c));
            } else {
                char v = shown[r][c];
                if (kind == MEMORY && v == '#') // hidden mark in Memory XO
                    text = "?";
                else if (v != ' ' && v != '#')
                    text = QString(QChar(v));
            }
            cells[i]->setText(text);
            bool picked = r == fromRow && c == fromCol;
            cells[i]->setStyleSheet(picked ? "background:#e6b422; color:#000000;" : "");
        }

        for (int i = 0; i < int(digits.size()); i++) {
            int d = i + 1;
            bool used = false;
            for (const auto &row : numBoard->get_board_matrix())
                for (int v : row)
                    if (v == d)
                        used = true;
            digits[i]->setEnabled(!used
                                  && d % 2 == numEngine->get_current_player().get_symbol() % 2);
            digits[i]->setChecked(d == chosenDigit);
        }

        std::string name = numEngine ? numEngine->get_current_player().get_name()
                                     : charEngine->get_current_player().get_name();
        QString text = QString::fromStdString(name) + "'s turn";
        if (!running())
            text = QString::fromStdString(numEngine ? numEngine->get_status_message()
                                                    : charEngine->get_status_message());
        else if (noMoves)
            text = "Draw! No moves left.";
        else if (thinking)
            text = "AI is thinking...";
        else if (numEngine)
            text += numEngine->get_current_player().get_symbol() == 1 ? " (odd numbers)"
                                                                      : " (even numbers)";
        else if (kind != WORD) // Word has no fixed symbol
            text += QString(" (") + QChar(charEngine->get_current_player().get_symbol()) + ")";

        // SUS: show the score
        if (kind == SUS_G && charBoard) {
            if (auto *sb = dynamic_cast<SUSBoard *>(charBoard.get()))
                text += QString("   |   S: %1  U: %2").arg(sb->get_score_s()).arg(sb->get_score_u());
        }
        status->setText(text);
    }
};

const char *STYLE = R"(
    QWidget { color: #000000; font-size: 18px; }
    QLabel#header { font-size: 32px; font-weight: bold; padding: 12px; color: #000000; }
    QPushButton {
        background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffe27a, stop:1 #d4a017);
        color: #000000; border: 1px solid #b8860b; border-radius: 12px; padding: 10px; font-weight: bold;
    }
    QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #fff0a8, stop:1 #e6b422); }
    QPushButton:checked { background: #fff8dc; border: 2px solid #8a6700; }
    QPushButton:disabled { background: #e8dfc4; color: #a89a70; border-color: #d6c99a; }
    QCheckBox::indicator { width: 24px; height: 24px; border: 2px solid #b8860b; border-radius: 4px; background: #fffaf0; }
    QCheckBox::indicator:checked { background: #d4a017; }
    QPushButton#cell { background: #ffffff; color: #000000; border: 2px solid #c9a227; font-size: 36px; }
    QPushButton#cell:hover { background: #fff1c1; }
    QDialog { background: #fffaf0; }
    QLineEdit { background: #fffdf5; color: #000000; border: 1px solid #c9a227;
                border-radius: 6px; padding: 4px; }
)";

#ifndef GUI_TEST
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyleSheet(STYLE);
    MainWindow window;
    window.show();
    return app.exec();
}
#endif