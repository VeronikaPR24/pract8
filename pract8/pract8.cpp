// pract8.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
using namespace std;
int positions[10];
bool finished[10];
int id_winner = -1;
int finished_count = 0;
char track[50];
int places[10];
int finish_order[10];
int order_index = 0;

void ShowTurtle() {
    system("cls");
    cout << "Черепашки бегают :D\n";
    for (int i = 0; i < 50; i++) {
        if (i == 49) {
            track[i] = '|';
        }
        else {
            track[i] = '_';
        }
    }

    for (int i = 0; i < 10; i++) {
        if (!finished[i] && positions[i] < 50) {
            track[positions[i]] = '0' + i;
        }
    }

    for (int i = 0; i < 50; i++) {
        cout << track[i];
    }
    
    if (finished_count == 10) {
        for (int place = 1; place <= finished_count; place++) {
            if (place < order_index) {
                int turtle_id = finish_order[place];
                places[turtle_id] = place;
            }
        }

        for (int i = 0; i < 10; i++) {
            if (places[i] == 0) {
                places[i] = finished_count + 1;
            }
        }

        cout << "\nМеста:\n";
        for (int i = 0; i < 10; i++) {
            cout << i + 1 << ". Черепаха " << finish_order[i];
            if (i == 0) cout << " - Победитель";
            cout << "\n";
        }
    }
}

DWORD WINAPI TurtleThread(LPVOID num) {
	int* num_id_turtle = (int*)num;
	int id_turtle = *num_id_turtle;
    srand(GetCurrentThreadId() + id_turtle);
	while (finished_count < 10) {
        if (finished[id_turtle]) {
            return 0;
        }
		int zadershka = 1000 + (rand() % 3000);
		Sleep(zadershka);
        int step = rand() % 3;
        int new_position = positions[id_turtle] + step;
		if (new_position >= 49) {
			new_position = 49;
            positions[id_turtle] = new_position;
            finished[id_turtle] = true;
            finished_count++;
            if (id_winner == -1) {
                id_winner = id_turtle;
            }
            finish_order[order_index] = id_turtle;
            order_index++;
            return 0;
		}
		else {
			positions[id_turtle] = new_position;
		}
	}
    return 0;
}

int main() {
    setlocale(0, "rus");
    HANDLE threads[10];
    int turtle_id[10];

    ShowTurtle();
    Sleep(1000);

    for (int i = 0; i < 10; i++) {
        positions[i] = 0;
        finished[i] = false;
        turtle_id[i] = i;
    }
    ShowTurtle();

    for (int i = 0; i < 10; i++) {
        threads[i] = CreateThread(NULL, 0, TurtleThread, &turtle_id[i], 0, NULL);

        if (threads[i] == NULL) {
            return GetLastError();
        }
    }

    while (finished_count < 10) {
        ShowTurtle();
        Sleep(500);
    }
    WaitForMultipleObjects(10, threads, TRUE, INFINITE);
    ShowTurtle();
    
    return 0;
}
