#ifndef TYPES_H
#define TYPES_H

typedef struct {
  int hp;
  int row;
  int col;
    int RoomId;
    int status;
}Monster;

typedef struct{
  int row;
  int col;
}Object;


typedef struct {
    char name;
    int hp;
    int row;
    int col;
    int RoomId;
}Character;

typedef struct {
    int MonsterCapacity;
    int ObjectCapacity;

    int StartingRow;
    int StartingCol;
    int Height;
    int Width;

    int CurrentMonsterCapacity;
    int CurrentHeroCapacity;
    int CurrentObjectCapacity;

    Object object;
    Monster *monsters;
}Room;

typedef struct {
    Room *rooms;
    int RoomCount;

    Character characters[5];
    int CharacterCount;

    int MonsterCount;
}Board;


#endif // TYPES_H