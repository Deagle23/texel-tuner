#pragma once

#include <array>
#define TAPERED 1

#include "./Eval.hpp"
#include "./base.h"


using namespace chess;

static void pushBack(parameters_t& params, const double& value) {
    std::array<double, 2> x = {value, value};
    params.push_back(x);
}

static void push2Back(parameters_t& params, const double& value, const double& value2) {
    std::array<double, 2> x = {value, value2};
    params.push_back(x);
}

static void addList(parameters_t& params, const int* l, const int& size) {
    for (int i=0;i<size;++i) {
        pushBack(params, l[i]);
    }
}

static void add2List(parameters_t& params, const int* l, const int* m, const int& size) {
    for (int i=0;i<size;++i) {
        push2Back(params, l[i], m[i]);
    }
}

static void printParam(const std::string name, const parameters_t& param, const int& i) {
    std::cout << name << " middlegame param: " << static_cast<int>(param[i][0]) << "\n";
    std::cout << name << " endgame param: " << static_cast<int>(param[i][1]) << "\n";
    std::cout << name << " combined params: [" << static_cast<int>(param[i][0]) << ", " << static_cast<int>(param[i][1]) << "]\n";
}

static void printList(const parameters_t& param, const int& start, const int& size, const int& phase) {
    std::cout << "[";
    for (int i=0;i<8;i++) {
        for (int j=0;j<8;j++) {
            std::cout << static_cast<int>(param[start + i * 8 + j][phase]) << ",";
        }
        std::cout << "\n";
    }
    std::cout << "]\n";
} 

static void print2List(const parameters_t& param, const int& start, const int& size) {
    std::cout << "[";
    for (int i=0;i<8;i++) {
        for (int j=0;j<8;j++) {
            std::cout << "["<< static_cast<int>(param[start + i * 8 + j][0]) << "," << static_cast<int>(param[start + i * 8 + j][1]) << "]";
            if (j != 7) {
                std::cout << ", ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "]\n";
}

static void printParamList(const std::string name, const parameters_t& param, const int& i, const int& size=64) {
    std::cout << name << " middlegame param: \n"; printList(param, i, size, 0);
    std::cout << name << " endgame param: \n"; printList(param, i, size, 1);
    std::cout << name << " combined params: \n"; print2List(param, i, size);
}

class EvalClass {

    public:
        constexpr static bool includes_additional_score = false;
        constexpr static bool supports_external_chess_eval = true;

        // Dataset filtering & loading
        constexpr static bool filter_in_check = true;
        constexpr static bool enable_qsearch = false;
        constexpr static int32_t data_load_print_interval = 100000;

        // Tuning hyperparameters
        constexpr static bool retune_from_zero = false;
        constexpr static tune_t preferred_k = 0.0;
        constexpr static tune_t initial_learning_rate = 1.0;
        constexpr static int32_t max_epoch = 5000;
        constexpr static bool adam_bias_correction = true;
        constexpr static int32_t learning_rate_drop_interval = 1000;
        constexpr static tune_t learning_rate_drop_ratio = 0.5;

        static parameters_t get_initial_parameters() {
            parameters_t params = parameters_t();

            //Material
            pushBack(params, PAWN_VALUE); //0
            pushBack(params, KNIGHT_VALUE); //1
            pushBack(params, BISHOP_VALUE); //2
            pushBack(params, ROOK_VALUE); //3
            pushBack(params, QUEEN_VALUE); //4


            //PSQT
            add2List(params, PAWN_TABLE, PAWN_ENDGAME_TABLE, 64); //5
            addList(params, KNIGHT_TABLE, 64); //69
            addList(params, BISHOP_TABLE, 64); //133
            addList(params, ROOK_TABLE, 64); //197
            addList(params, QUEEN_TABLE, 64);//261
            add2List(params, KING_TABLE, KING_ENDGAME_TABLE, 64); //325


            //Mobility
            push2Back(params, PAWN_MB[0], PAWN_MB[1]); //389
            push2Back(params, KNIGHT_MB[0], KNIGHT_MB[1]); //390
            push2Back(params, BISHOP_MB[0], BISHOP_MB[1]); //391
            push2Back(params, ROOK_MB[0], ROOK_MB[1]); //392
            push2Back(params, QUEEN_MB[0], QUEEN_MB[1]); //393
            push2Back(params, KING_MB[0], KING_MB[1]); //394
            //Mobility misc
            pushBack(params, KING_SLIDING_MB); //395
            pushBack(params, OTHER_SIDE_MOBILITY_BONUS); //396

            //Pawn eval
            pushBack(params, PASSED_PAWN_BONUS); //397
            pushBack(params, -STACKED_PENALTY); //398

            //Misc
            pushBack(params, CENTRE_BONUS); //399
            pushBack(params, TEMPO_BONUS); //400
            pushBack(params, CONTEMPT); //401

            return params;
        };
        static EvalResult get_fen_eval_result(const std::string& fen) {
            Board board = Board(fen);
            return evalBoard(board);
        }
        static EvalResult get_external_eval_result(const Board& board) {
            return evalBoard(board);
        };

        static void print_parameters(const parameters_t& parameters) {
            printParam("Pawn material", parameters, 0);
            printParam("Knight material", parameters, 1);
            printParam("Bishop material", parameters, 2);
            printParam("Rook material", parameters, 3);
            printParam("Queen material", parameters, 4);


            printParamList("Pawn PSQT", parameters, 5);
            printParamList("Knight PSQT", parameters, 69);
            printParamList("Bishop PSQT", parameters, 133);
            printParamList("Rook PSQT", parameters, 197);
            printParamList("Queen PSQT", parameters, 261);
            printParamList("King PSQT", parameters, 325);


            printParam("Pawn mobility", parameters, 389);
            printParam("Knight mobility", parameters, 390);
            printParam("Bishop mobility", parameters, 391);
            printParam("Rook mobility", parameters, 392);
            printParam("Queen mobility", parameters, 393);
            printParam("King mobility", parameters, 394);
            printParam("King sliding mobility", parameters, 395);
            printParam("Other side mobillity bonus", parameters, 396);

            
            printParam("Passed pawn bonus", parameters, 397);
            printParam("Stacked pawns penalty", parameters, 398);


            printParam("Center bonus", parameters, 399);
            printParam("Tempo bonus", parameters, 400);
            printParam("Contempt penalty", parameters, 401);
        }

};
