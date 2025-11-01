#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

enum class Color
{
    WHITE,
    BLACK,
    NONE
};
enum class PieceType
{
    KING,
    QUEEN,
    ROOK,
    BISHOP,
    KNIGHT,
    PAWN,
    NONE
};

class Position
{
public:
    int row;
    int col;

    Position(int r = -1, int c = -1) : row(r), col(c) {}

    bool isValid() const
    {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }

    bool operator==(const Position &other) const
    {
        return row == other.row && col == other.col;
    }

    bool operator!=(const Position &other) const
    {
        return !(*this == other);
    }

    string toString() const
    {
        if (!isValid())
            return "invalid";
        string result = "";
        result += char('a' + col);
        result += char('8' - row);
        return result;
    }

    static Position fromString(const string &str)
    {
        if (str.length() < 2)
            return Position(-1, -1);
        int col = str[0] - 'a';
        int row = 8 - (str[1] - '0');
        return Position(row, col);
    }
};

class GameHistory
{
private:
    vector<string> moves;

public:
    void addMove(const string &move)
    {
        moves.push_back(move);
    }

    void displayLastMoves(int count = 10) const
    {
        cout << "Last " << count << " moves:\n";
        int start = max(0, (int)moves.size() - count);
        for (int i = start; i < moves.size(); i++)
        {
            cout << (i + 1) << ". " << moves[i] << "\n";
        }
    }

    void displayAllMoves() const
    {
        cout << "Complete move history:\n";
        for (int i = 0; i < moves.size(); i++)
        {
            cout << (i + 1) << ". " << moves[i] << "\n";
        }
    }

    int getMoveCount() const
    {
        return moves.size();
    }

    void removeLastMove()
    {
        if (!moves.empty())
        {
            moves.pop_back();
        }
    }

    void clear()
    {
        moves.clear();
    }
};

class Piece
{
protected:
    Color color;
    PieceType type;
    bool hasMoved;

public:
    Piece(Color c, PieceType t) : color(c), type(t), hasMoved(false) {}
    virtual ~Piece() = default;

    Color getColor() const { return color; }
    PieceType getType() const { return type; }
    bool getHasMoved() const { return hasMoved; }
    void setHasMoved(bool moved) { hasMoved = moved; }

    virtual vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const = 0;
    virtual vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const = 0;
    virtual shared_ptr<Piece> clone() const = 0;
    virtual int getValue() const = 0;

    char getSymbol() const
    {
        if (type == PieceType::NONE)
            return '.';

        char symbol;
        switch (type)
        {
        case PieceType::KING:
            symbol = 'K';
            break;
        case PieceType::QUEEN:
            symbol = 'Q';
            break;
        case PieceType::ROOK:
            symbol = 'R';
            break;
        case PieceType::BISHOP:
            symbol = 'B';
            break;
        case PieceType::KNIGHT:
            symbol = 'N';
            break;
        case PieceType::PAWN:
            symbol = 'P';
            break;
        default:
            symbol = '?';
        }
        return (color == Color::WHITE) ? symbol : tolower(symbol);
    }

    string getName() const
    {
        string names[] = {"King", "Queen", "Rook", "Bishop", "Knight", "Pawn", "None"};
        return names[static_cast<int>(type)];
    }
};

class King : public Piece
{
public:
    King(Color c) : Piece(c, PieceType::KING) {}

    vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

        for (auto &dir : directions)
        {
            Position newPos(current.row + dir[0], current.col + dir[1]);
            if (newPos.isValid())
            {
                auto piece = board[newPos.row][newPos.col];
                if (!piece || piece->getColor() != color)
                {
                    moves.push_back(newPos);
                }
            }
        }

        return moves;
    }

    vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        return getPossibleMoves(current, board);
    }

    shared_ptr<Piece> clone() const override
    {
        auto newKing = make_shared<King>(*this);
        newKing->setHasMoved(this->hasMoved);
        return newKing;
    }

    int getValue() const override
    {
        return 0; // King value not counted in material
    }
};

class Queen : public Piece
{
public:
    Queen(Color c) : Piece(c, PieceType::QUEEN) {}

    vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int directions[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

        for (auto &dir : directions)
        {
            for (int i = 1; i < 8; i++)
            {
                Position newPos(current.row + dir[0] * i, current.col + dir[1] * i);
                if (!newPos.isValid())
                    break;

                auto piece = board[newPos.row][newPos.col];
                if (!piece)
                {
                    moves.push_back(newPos);
                }
                else
                {
                    if (piece->getColor() != color)
                    {
                        moves.push_back(newPos);
                    }
                    break;
                }
            }
        }

        return moves;
    }

    vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        return getPossibleMoves(current, board);
    }

    shared_ptr<Piece> clone() const override
    {
        auto newQueen = make_shared<Queen>(*this);
        newQueen->setHasMoved(this->hasMoved);
        return newQueen;
    }

    int getValue() const override
    {
        return 9;
    }
};

class Rook : public Piece
{
public:
    Rook(Color c) : Piece(c, PieceType::ROOK) {}

    vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        for (auto &dir : directions)
        {
            for (int i = 1; i < 8; i++)
            {
                Position newPos(current.row + dir[0] * i, current.col + dir[1] * i);
                if (!newPos.isValid())
                    break;

                auto piece = board[newPos.row][newPos.col];
                if (!piece)
                {
                    moves.push_back(newPos);
                }
                else
                {
                    if (piece->getColor() != color)
                    {
                        moves.push_back(newPos);
                    }
                    break;
                }
            }
        }

        return moves;
    }

    vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        return getPossibleMoves(current, board);
    }

    shared_ptr<Piece> clone() const override
    {
        auto newRook = make_shared<Rook>(*this);
        newRook->setHasMoved(this->hasMoved);
        return newRook;
    }

    int getValue() const override
    {
        return 5;
    }
};

class Bishop : public Piece
{
public:
    Bishop(Color c) : Piece(c, PieceType::BISHOP) {}

    vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int directions[4][2] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

        for (auto &dir : directions)
        {
            for (int i = 1; i < 8; i++)
            {
                Position newPos(current.row + dir[0] * i, current.col + dir[1] * i);
                if (!newPos.isValid())
                    break;

                auto piece = board[newPos.row][newPos.col];
                if (!piece)
                {
                    moves.push_back(newPos);
                }
                else
                {
                    if (piece->getColor() != color)
                    {
                        moves.push_back(newPos);
                    }
                    break;
                }
            }
        }

        return moves;
    }

    vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        return getPossibleMoves(current, board);
    }

    shared_ptr<Piece> clone() const override
    {
        auto newBishop = make_shared<Bishop>(*this);
        newBishop->setHasMoved(this->hasMoved);
        return newBishop;
    }

    int getValue() const override
    {
        return 3;
    }
};

class Knight : public Piece
{
public:
    Knight(Color c) : Piece(c, PieceType::KNIGHT) {}

    vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int movesList[8][2] = {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}};

        for (auto &move : movesList)
        {
            Position newPos(current.row + move[0], current.col + move[1]);
            if (newPos.isValid())
            {
                auto piece = board[newPos.row][newPos.col];
                if (!piece || piece->getColor() != color)
                {
                    moves.push_back(newPos);
                }
            }
        }

        return moves;
    }

    vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        return getPossibleMoves(current, board);
    }

    shared_ptr<Piece> clone() const override
    {
        auto newKnight = make_shared<Knight>(*this);
        newKnight->setHasMoved(this->hasMoved);
        return newKnight;
    }

    int getValue() const override
    {
        return 3;
    }
};

class Pawn : public Piece
{
public:
    Pawn(Color c) : Piece(c, PieceType::PAWN) {}

    vector<Position> getPossibleMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int direction = (color == Color::WHITE) ? -1 : 1;
        int startRow = (color == Color::WHITE) ? 6 : 1;

        Position oneForward(current.row + direction, current.col);
        if (oneForward.isValid() && !board[oneForward.row][oneForward.col])
        {
            moves.push_back(oneForward);

            if (current.row == startRow)
            {
                Position twoForward(current.row + 2 * direction, current.col);
                if (!board[twoForward.row][twoForward.col])
                {
                    moves.push_back(twoForward);
                }
            }
        }

        return moves;
    }

    vector<Position> getAttackMoves(const Position &current, const vector<vector<shared_ptr<Piece>>> &board) const override
    {
        vector<Position> moves;

        int direction = (color == Color::WHITE) ? -1 : 1;

        Position leftCapture(current.row + direction, current.col - 1);
        if (leftCapture.isValid())
        {
            auto leftPiece = board[leftCapture.row][leftCapture.col];
            if (leftPiece && leftPiece->getColor() != color)
            {
                moves.push_back(leftCapture);
            }
        }

        Position rightCapture(current.row + direction, current.col + 1);
        if (rightCapture.isValid())
        {
            auto rightPiece = board[rightCapture.row][rightCapture.col];
            if (rightPiece && rightPiece->getColor() != color)
            {
                moves.push_back(rightCapture);
            }
        }

        return moves;
    }

    shared_ptr<Piece> clone() const override
    {
        auto newPawn = make_shared<Pawn>(*this);
        newPawn->setHasMoved(this->hasMoved);
        return newPawn;
    }

    int getValue() const override
    {
        return 1;
    }
};

class BoardState
{
public:
    vector<vector<shared_ptr<Piece>>> board;
    Color currentPlayer;
    Position whiteKingPos;
    Position blackKingPos;
    int fullMoveNumber;
    int halfMoveClock;

    BoardState(const vector<vector<shared_ptr<Piece>>> &b, Color cp, Position wk, Position bk, int fmn, int hmc)
        : board(8, vector<shared_ptr<Piece>>(8, nullptr)), currentPlayer(cp), whiteKingPos(wk), blackKingPos(bk), fullMoveNumber(fmn), halfMoveClock(hmc)
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (b[i][j])
                {
                    board[i][j] = b[i][j]->clone();
                }
            }
        }
    }
};

class ChessBoard
{
private:
    vector<vector<shared_ptr<Piece>>> board;
    Color currentPlayer;
    Position whiteKingPos;
    Position blackKingPos;
    GameHistory history;
    int halfMoveClock;
    int fullMoveNumber;
    vector<BoardState> boardHistory;

public:
    ChessBoard() : board(8, vector<shared_ptr<Piece>>(8, nullptr)), currentPlayer(Color::WHITE),
                   halfMoveClock(0), fullMoveNumber(1)
    {
        initializeBoard();
        saveBoardState();
    }

    void initializeBoard()
    {
        for (int col = 0; col < 8; col++)
        {
            board[1][col] = make_shared<Pawn>(Color::BLACK);
            board[6][col] = make_shared<Pawn>(Color::WHITE);
        }

        board[0][0] = make_shared<Rook>(Color::BLACK);
        board[0][1] = make_shared<Knight>(Color::BLACK);
        board[0][2] = make_shared<Bishop>(Color::BLACK);
        board[0][3] = make_shared<Queen>(Color::BLACK);
        board[0][4] = make_shared<King>(Color::BLACK);
        blackKingPos = Position(0, 4);
        board[0][5] = make_shared<Bishop>(Color::BLACK);
        board[0][6] = make_shared<Knight>(Color::BLACK);
        board[0][7] = make_shared<Rook>(Color::BLACK);

        board[7][0] = make_shared<Rook>(Color::WHITE);
        board[7][1] = make_shared<Knight>(Color::WHITE);
        board[7][2] = make_shared<Bishop>(Color::WHITE);
        board[7][3] = make_shared<Queen>(Color::WHITE);
        board[7][4] = make_shared<King>(Color::WHITE);
        whiteKingPos = Position(7, 4);
        board[7][5] = make_shared<Bishop>(Color::WHITE);
        board[7][6] = make_shared<Knight>(Color::WHITE);
        board[7][7] = make_shared<Rook>(Color::WHITE);
    }

    void saveBoardState()
    {
        boardHistory.push_back(BoardState(board, currentPlayer, whiteKingPos, blackKingPos, fullMoveNumber, halfMoveClock));
    }

    bool undoMove()
    {
        if (boardHistory.size() <= 1)
            return false;

        boardHistory.pop_back();
        BoardState previousState = boardHistory.back();

        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                board[i][j] = previousState.board[i][j];
            }
        }

        currentPlayer = previousState.currentPlayer;
        whiteKingPos = previousState.whiteKingPos;
        blackKingPos = previousState.blackKingPos;
        fullMoveNumber = previousState.fullMoveNumber;
        halfMoveClock = previousState.halfMoveClock;

        history.removeLastMove();
        return true;
    }

    void display() const
    {
        cout << "\n  a b c d e f g h\n";
        for (int row = 0; row < 8; row++)
        {
            cout << 8 - row << " ";
            for (int col = 0; col < 8; col++)
            {
                if (board[row][col])
                {
                    cout << board[row][col]->getSymbol() << " ";
                }
                else
                {
                    cout << ". ";
                }
            }
            cout << 8 - row << "\n";
        }
        cout << "  a b c d e f g h\n";

        cout << "Current player: " << (currentPlayer == Color::WHITE ? "White" : "Black") << "\n";
        cout << "Move: " << fullMoveNumber << "\n";
    }

    void displayDetailed() const
    {
        display();
        cout << "Half-move clock: " << halfMoveClock << "\n";
        cout << "Full move number: " << fullMoveNumber << "\n";

        int whiteMaterial = calculateMaterial(Color::WHITE);
        int blackMaterial = calculateMaterial(Color::BLACK);
        cout << "Material - White: " << whiteMaterial << ", Black: " << blackMaterial << "\n";

        if (isInCheck(Color::WHITE))
            cout << "White is in check!\n";
        if (isInCheck(Color::BLACK))
            cout << "Black is in check!\n";
    }

    int calculateMaterial(Color color) const
    {
        int material = 0;
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                if (board[i][j] && board[i][j]->getColor() == color)
                {
                    material += board[i][j]->getValue();
                }
            }
        }
        return material;
    }

    bool isValidMove(const Position &from, const Position &to)
    {
        if (!from.isValid() || !to.isValid())
            return false;

        auto piece = board[from.row][from.col];
        if (!piece || piece->getColor() != currentPlayer)
            return false;

        auto possibleMoves = piece->getPossibleMoves(from, board);
        auto attackMoves = piece->getAttackMoves(from, board);

        bool isPossibleMove = find(possibleMoves.begin(), possibleMoves.end(), to) != possibleMoves.end();
        bool isAttackMove = find(attackMoves.begin(), attackMoves.end(), to) != attackMoves.end();

        if (!isPossibleMove && !isAttackMove)
            return false;

        auto tempBoard = *this;
        if (!tempBoard.makeMoveInternal(from, to))
        {
            return false;
        }

        if (tempBoard.isInCheck(currentPlayer))
        {
            return false;
        }

        return true;
    }

    bool makeMove(const Position &from, const Position &to)
    {
        if (!isValidMove(from, to))
        {
            return false;
        }

        string moveNotation = from.toString() + " to " + to.toString();
        history.addMove(moveNotation);

        auto piece = board[from.row][from.col];
        bool isCapture = (board[to.row][to.col] != nullptr);

        if (piece->getType() == PieceType::PAWN || isCapture)
        {
            halfMoveClock = 0;
        }
        else
        {
            halfMoveClock++;
        }

        board[to.row][to.col] = piece;
        board[from.row][from.col] = nullptr;
        piece->setHasMoved(true);

        if (piece->getType() == PieceType::KING)
        {
            if (currentPlayer == Color::WHITE)
            {
                whiteKingPos = to;
            }
            else
            {
                blackKingPos = to;
            }
        }

        if (piece->getType() == PieceType::PAWN && (to.row == 0 || to.row == 7))
        {
            promotePawn(to);
        }

        if (currentPlayer == Color::BLACK)
        {
            fullMoveNumber++;
        }

        currentPlayer = (currentPlayer == Color::WHITE) ? Color::BLACK : Color::WHITE;

        saveBoardState();
        return true;
    }

    bool makeMoveInternal(const Position &from, const Position &to)
    {
        auto piece = board[from.row][from.col];
        if (!piece)
            return false;

        board[to.row][to.col] = piece;
        board[from.row][from.col] = nullptr;

        if (piece->getType() == PieceType::KING)
        {
            if (piece->getColor() == Color::WHITE)
            {
                whiteKingPos = to;
            }
            else
            {
                blackKingPos = to;
            }
        }
        return true;
    }

    void promotePawn(const Position &pos)
    {
        cout << "Pawn promotion for " << (currentPlayer == Color::WHITE ? "White" : "Black") << "!\n";
        cout << "Choose (Q)ueen, (R)ook, (B)ishop, (K)night: ";

        char choice;
        cin >> choice;
        cin.ignore(); // Clear input buffer

        switch (toupper(choice))
        {
        case 'Q':
            board[pos.row][pos.col] = make_shared<Queen>(currentPlayer);
            break;
        case 'R':
            board[pos.row][pos.col] = make_shared<Rook>(currentPlayer);
            break;
        case 'B':
            board[pos.row][pos.col] = make_shared<Bishop>(currentPlayer);
            break;
        case 'K':
        case 'N':
            board[pos.row][pos.col] = make_shared<Knight>(currentPlayer);
            break;
        default:
            board[pos.row][pos.col] = make_shared<Queen>(currentPlayer);
        }
    }

    bool isInCheck(Color color) const
    {
        Position kingPos = (color == Color::WHITE) ? whiteKingPos : blackKingPos;

        for (int row = 0; row < 8; row++)
        {
            for (int col = 0; col < 8; col++)
            {
                auto piece = board[row][col];
                if (piece && piece->getColor() != color)
                {
                    auto moves = piece->getAttackMoves(Position(row, col), board);
                    if (find(moves.begin(), moves.end(), kingPos) != moves.end())
                    {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool isCheckmate(Color color)
    {
        if (!isInCheck(color))
            return false;

        for (int fromRow = 0; fromRow < 8; fromRow++)
        {
            for (int fromCol = 0; fromCol < 8; fromCol++)
            {
                auto piece = board[fromRow][fromCol];
                if (piece && piece->getColor() == color)
                {
                    auto moves = piece->getPossibleMoves(Position(fromRow, fromCol), board);
                    auto attacks = piece->getAttackMoves(Position(fromRow, fromCol), board);

                    for (auto &to : moves)
                    {
                        if (isValidMove(Position(fromRow, fromCol), to))
                        {
                            return false;
                        }
                    }

                    for (auto &to : attacks)
                    {
                        if (isValidMove(Position(fromRow, fromCol), to))
                        {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }

    bool isStalemate(Color color)
    {
        if (isInCheck(color))
            return false;

        for (int fromRow = 0; fromRow < 8; fromRow++)
        {
            for (int fromCol = 0; fromCol < 8; fromCol++)
            {
                auto piece = board[fromRow][fromCol];
                if (piece && piece->getColor() == color)
                {
                    auto moves = piece->getPossibleMoves(Position(fromRow, fromCol), board);
                    auto attacks = piece->getAttackMoves(Position(fromRow, fromCol), board);

                    for (auto &to : moves)
                    {
                        if (isValidMove(Position(fromRow, fromCol), to))
                        {
                            return false;
                        }
                    }

                    for (auto &to : attacks)
                    {
                        if (isValidMove(Position(fromRow, fromCol), to))
                        {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }

    void displayMoveHistory() const
    {
        history.displayAllMoves();
    }

    void displayLastMoves(int count = 10) const
    {
        history.displayLastMoves(count);
    }

    Color getCurrentPlayer() const { return currentPlayer; }
    int getFullMoveNumber() const { return fullMoveNumber; }
    GameHistory &getHistory() { return history; }
};

class ChessGame
{
private:
    ChessBoard board;
    bool gameOver;

public:
    ChessGame() : gameOver(false) {}

    void displayHelp()
    {
        cout << "\n=== Chess Game Help ===\n";
        cout << "Commands:\n";
        cout << "  move <from> <to>  - Make a move (e.g., 'move e2 e4')\n";
        cout << "  undo              - Undo last move\n";
        cout << "  history           - Show move history\n";
        cout << "  status            - Show game status\n";
        cout << "  board             - Display board\n";
        cout << "  help              - Show this help\n";
        cout << "  quit              - Exit game\n";
        cout << "\nMove format: <file><rank> (e.g., e2, g8, a1)\n";
        cout << "Files: a-h, Ranks: 1-8\n";
    }

    void play()
    {
        cout << "=== Welcome to Chess! ===\n";
        displayHelp();

        while (!gameOver)
        {
            board.display();

            if (board.isCheckmate(board.getCurrentPlayer()))
            {
                cout << "Checkmate! "
                     << (board.getCurrentPlayer() == Color::WHITE ? "Black" : "White")
                     << " wins!\n";
                gameOver = true;
                continue;
            }

            if (board.isStalemate(board.getCurrentPlayer()))
            {
                cout << "Stalemate! Draw game!\n";
                gameOver = true;
                continue;
            }

            if (board.isInCheck(board.getCurrentPlayer()))
            {
                cout << "CHECK!\n";
            }

            cout << "\nEnter command: ";
            string command;
            getline(cin, command);

            if (command == "quit")
            {
                break;
            }
            else if (command == "help")
            {
                displayHelp();
            }
            else if (command == "history")
            {
                board.displayMoveHistory();
            }
            else if (command == "status")
            {
                board.displayDetailed();
            }
            else if (command == "board")
            {
                board.display();
            }
            else if (command == "undo")
            {
                if (board.undoMove())
                {
                    cout << "Last move undone.\n";
                }
                else
                {
                    cout << "Cannot undo.\n";
                }
            }
            else if (command.substr(0, 4) == "move")
            {
                processMoveCommand(command);
            }
            else
            {
                cout << "Unknown command. Type 'help' for assistance.\n";
            }
        }

        cout << "Game over!\n";
        board.displayMoveHistory();
    }

    void processMoveCommand(const string &command)
    {
        vector<string> tokens;
        string token;
        for (char c : command)
        {
            if (c == ' ')
            {
                if (!token.empty())
                {
                    tokens.push_back(token);
                    token.clear();
                }
            }
            else
            {
                token += c;
            }
        }
        if (!token.empty())
        {
            tokens.push_back(token);
        }

        if (tokens.size() != 3)
        {
            cout << "Invalid move format. Use: move <from> <to>\n";
            return;
        }

        Position from = Position::fromString(tokens[1]);
        Position to = Position::fromString(tokens[2]);

        if (!from.isValid() || !to.isValid())
        {
            cout << "Invalid positions. Use format like: move e2 e4\n";
            return;
        }

        if (board.makeMove(from, to))
        {
            cout << "Move successful: " << tokens[1] << " to " << tokens[2] << "\n";
        }
        else
        {
            cout << "Invalid move! Try again.\n";
        }
    }
};

int main()
{
    ChessGame game;
    game.play();
    return 0;
}