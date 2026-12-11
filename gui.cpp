#include <QApplication>
#include <QCheckBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <functional>

#include "Infinity_Game.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Numerical_AI.h"
#include "PyramidTicTacToe.h"
#include "TicTacToe.h"

enum GameKind { NUMERICAL, PYRAMID, FOUR, INFINITE_XO };
const char* TITLES[] = {"Numerical Tic-Tac-Toe", "Pyramid Tic-Tac-Toe", "4x4 Tic-Tac-Toe", "Infinity Tic-Tac-Toe"};

// The icons are drawn in code, so no image files are needed
QIcon makeIcon(int kind) {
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
        for (int i = 0; i < 3; i++) p.drawRect(20 + 8 * i, 28, 8, 8);
        for (int i = 0; i < 5; i++) p.drawRect(12 + 8 * i, 38, 8, 8);
    } else if (kind == FOUR) {
        for (int i = 0; i <= 4; i++) {
            p.drawLine(14, 14 + 9 * i, 50, 14 + 9 * i);
            p.drawLine(14 + 9 * i, 14, 14 + 9 * i, 50);
        }
    } else {
        QFont f = p.font();
        f.setBold(true);
        f.setPixelSize(kind == NUMERICAL ? 30 : 46);
        p.setFont(f);
        p.drawText(pix.rect(), Qt::AlignCenter, kind == NUMERICAL ? QString("15") : QString(QChar(0x221E)));
    }
    return QIcon(pix);
}

class MainWindow : public QWidget {
    QStackedWidget* pages = new QStackedWidget;
    QCheckBox* vsComputer = new QCheckBox("Play against AI");
    QLabel* title = new QLabel;
    QLabel* status = new QLabel;
    QGridLayout* grid = new QGridLayout;
    QHBoxLayout* numbers = new QHBoxLayout;
    std::vector<QPushButton*> cells, digits;

    GameKind kind = NUMERICAL;
    // Numerical uses int, the other three games use char
    std::shared_ptr<bgf::Board<int>> numBoard;
    std::shared_ptr<bgf::Board<char>> charBoard;
    std::unique_ptr<bgf::GameEngine<int>> numEngine;
    std::unique_ptr<bgf::GameEngine<char>> charEngine;

    int chosenDigit = 0;
    int fromRow = -1, fromCol = -1;
    int gameId = 0;          // cancels a pending computer move when a game restarts
    bool thinking = false;
    bool noMoves = false;

public:
    MainWindow() {
        setWindowTitle("Board Games");
        resize(620, 720);
        (new QVBoxLayout(this))->addWidget(pages);
        pages->addWidget(makeMenu());
        pages->addWidget(makeGamePage());
    }

private:
    QWidget* makeMenu() {
        auto page = new QWidget;
        auto layout = new QVBoxLayout(page);
        auto header = new QLabel("Board Games");
        header->setObjectName("header");
        header->setAlignment(Qt::AlignCenter);
        layout->addStretch();
        layout->addWidget(header);
        for (int i = 0; i < 4; i++) {
            auto button = new QPushButton(QString("  ") + TITLES[i]);
            button->setIcon(makeIcon(i));
            button->setIconSize(QSize(48, 48));
            button->setMinimumHeight(72);
            connect(button, &QPushButton::clicked, this, [this, i] { startGame(GameKind(i)); });
            layout->addWidget(button);
        }
        layout->addWidget(vsComputer, 0, Qt::AlignCenter);
        layout->addStretch();
        return page;
    }

    QWidget* makeGamePage() {
        auto page = new QWidget;
        auto layout = new QVBoxLayout(page);
        title->setObjectName("header");
        title->setAlignment(Qt::AlignCenter);
        status->setAlignment(Qt::AlignCenter);
        auto back = new QPushButton("Menu");
        auto again = new QPushButton("New game");
        connect(back, &QPushButton::clicked, this, [this] { gameId++; pages->setCurrentIndex(0); });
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

    template <typename T>
    std::array<std::shared_ptr<bgf::Player<T>>, 2> makePlayers(T first, T second,
                                                               std::shared_ptr<bgf::Player<T>> computer) {
        auto p1 = std::make_shared<bgf::Player<T>>("Player 1", first, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<T>> p2 = computer;
        if (!vsComputer->isChecked())
            p2 = std::make_shared<bgf::Player<T>>("Player 2", second, bgf::PlayerType::HUMAN);
        return {p1, p2};
    }

    void startGame(GameKind k) {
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
            } else {
                charBoard = std::make_shared<InfinityBoard>();
                computer = std::make_shared<bgf::RandomPlayer<char>>("AI", 'O');
            }
            auto players = makePlayers<char>('X', 'O', computer);
            charEngine = std::make_unique<bgf::GameEngine<char>>(charBoard, players);
        }

        for (auto* w : cells) delete w;
        for (auto* w : digits) delete w;
        cells.clear();
        digits.clear();

        int rows = numBoard ? numBoard->get_rows() : charBoard->get_rows();
        int cols = numBoard ? numBoard->get_columns() : charBoard->get_columns();
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++) {
                auto cell = new QPushButton;
                cell->setObjectName("cell");
                cell->setFixedSize(95, 95);
                cells.push_back(cell);
                grid->addWidget(cell, r, c);
                if (charBoard && charBoard->get_cell(r, c) == '#') cell->hide();
                connect(cell, &QPushButton::clicked, this, [this, r, c] { cellClicked(r, c); });
            }
        grid->setAlignment(Qt::AlignCenter);

        if (k == NUMERICAL)
            for (int d = 1; d <= 9; d++) {
                auto button = new QPushButton(QString::number(d));
                button->setCheckable(true);
                digits.push_back(button);
                numbers->addWidget(button);
                connect(button, &QPushButton::clicked, this, [this, d] { chosenDigit = d; refresh(); });
            }

        title->setText(TITLES[k]);
        pages->setCurrentIndex(1);
        refresh();
    }

    bool running() const {
        auto s = numEngine ? numEngine->get_status() : charEngine->get_status();
        return s == bgf::GameStatus::IN_PROGRESS;
    }
    bool computerTurn() const {
        auto type = numEngine ? numEngine->get_current_player().get_type()
                              : charEngine->get_current_player().get_type();
        return type != bgf::PlayerType::HUMAN;
    }

    void cellClicked(int r, int c) {
        if (!running() || thinking || computerTurn()) return;
        bool moved = false;

        if (kind == NUMERICAL) {
            if (chosenDigit) moved = numEngine->submit_move(bgf::Move<int>(r, c, chosenDigit));
            if (moved) chosenDigit = 0;
        } else {
            char me = charEngine->get_current_player().get_symbol();
            if (kind != FOUR) {
                moved = charEngine->submit_move(bgf::Move<char>(r, c, me));
            } else if (charBoard->get_cell(r, c) == me) {      // pick a token
                fromRow = r;
                fromCol = c;
            } else if (fromRow >= 0) {                         // then pick where it goes
                moved = charEngine->submit_move(bgf::Move<char>(r, c, me, fromRow, fromCol));
                if (moved) fromRow = fromCol = -1;
            }
        }

        thinking = moved && running() && computerTurn();
        refresh();
        if (!thinking) return;

        int id = gameId;
        QTimer::singleShot(400, this, [this, id] {
            if (id != gameId) return;
            noMoves = !(numEngine ? numEngine->step_ai() : charEngine->step_ai());
            thinking = false;
            refresh();
        });
    }

    void refresh() {
        for (int i = 0; i < int(cells.size()); i++) {
            int cols = numBoard ? numBoard->get_columns() : charBoard->get_columns();
            int r = i / cols, c = i % cols;
            QString text;
            if (numBoard) {
                if (numBoard->get_cell(r, c) != 0) text = QString::number(numBoard->get_cell(r, c));
            } else {
                char v = charBoard->get_cell(r, c);
                if (v != ' ' && v != '#') text = QString(QChar(v));
            }
            cells[i]->setText(text);
            bool picked = r == fromRow && c == fromCol;
            cells[i]->setStyleSheet(picked ? "background:#d4af37; color:black;" : "");
        }

        for (int i = 0; i < int(digits.size()); i++) {
            int d = i + 1;
            bool used = false;
            for (const auto& row : numBoard->get_board_matrix())
                for (int v : row)
                    if (v == d) used = true;
            digits[i]->setEnabled(!used && d % 2 == numEngine->get_current_player().get_symbol() % 2);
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
            text += numEngine->get_current_player().get_symbol() == 1 ? " (odd numbers)" : " (even numbers)";
        else
            text += QString(" (") + QChar(charEngine->get_current_player().get_symbol()) + ")";
        status->setText(text);
    }
};

const char* STYLE = R"(
    QWidget { background: #000000; color: #d4af37; font-size: 18px; }
    QLabel#header { font-size: 32px; font-weight: bold; padding: 12px; }
    QPushButton {
        background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f7e08a, stop:1 #b8860b);
        color: #111111; border: 1px solid #f7e08a; border-radius: 12px; padding: 10px; font-weight: bold;
    }
    QPushButton:hover { background: #ffe699; }
    QPushButton:checked { background: #ffffff; }
    QPushButton:disabled { background: #333333; color: #666666; border-color: #333333; }
    QCheckBox::indicator { width: 18px; height: 18px; border: 2px solid #d4af37; border-radius: 4px; }
    QCheckBox::indicator:checked { background: #d4af37; }
    QPushButton#cell { background: #111111; color: #d4af37; border: 2px solid #d4af37; font-size: 36px; }
    QPushButton#cell:hover { background: #2a2410; }
)";

#ifndef GUI_TEST
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(STYLE);
    MainWindow window;
    window.show();
    return app.exec();
}
#endif
