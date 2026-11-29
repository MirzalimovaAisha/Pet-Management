#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PETS 5

// 반려동물 정보를 저장하는 구조체
struct Pet
{
    char name[50];
    char type[30];
    int age;
    int feedCount;
    char health[100];
};

// 반려동물 정보 저장 배열
struct Pet pets[MAX_PETS];

int petCount = 0;

// 함수 선언
void registerPet();
void showPets();
void feedPet();
void updateHealth();
void askContinue();
void showCat();
void showDog();
void showPetArt();


int main()
{
    int menu;

    showPetArt(); // 고양이와 강아지 그림 표시

    while (1)
    {

        printf("\n--------------------------------------------");
        printf("\n========== 반려동물 관리 프로그램 ==========");
        printf("\n--------------------------------------------\n\n");
        printf("        1. 반려동물 등록\n");
        printf("        2. 반려동물 정보 조회\n");
        printf("        3. 먹이 주기 기록\n");
        printf("        4. 건강 상태 입력\n");
        printf("        5. 닫기 (X)\n");
        printf("\n=============================================\n\n");

        printf("메뉴 선택: ");
        scanf_s("%d", &menu);

        printf("\n----------------------------------------------\n");

        switch (menu)
        {
        case 1:
            registerPet();
            break;

        case 2:
            showPets();
            break;

        case 3:
            feedPet();
            break;

        case 4:
            updateHealth();
            break;

        case 5:
            printf("프로그램을 종료합니다.\n");
            return 0;

        default:
            printf("잘못된 메뉴입니다.\n");
            break;
        }

        if (menu >= 1 && menu <= 4)
        {
            askContinue();
        }
    }

    return 0;
}


// 고양이 그림
void showCat()
{
    printf(" /\\_/\\\n");
    printf("( o.o )\n");
    printf(" > ^ <\n");
}


// 강아지 그림
void showDog()
{
    printf("     ___       ___\n");
    printf("    |   \\_____/   |\n");
    printf("   /  |\\/     \\/|  \\\n");
    printf("   \\_/ | /\\ /\\ | \\_/\n");
    printf("       |_\\/ \\/_|\n");
    printf("      /   \\o/   \\\n");
    printf("      \\___/\"\\___/\n");
}


// 반려동물 등록
void registerPet()
{
    int typeChoice;

    if (petCount >= MAX_PETS)
    {
        printf("\n더 이상 등록할 수 없습니다.\n");
        return;
    }

    printf("\n반려동물 이름: ");
    scanf_s("%49s", pets[petCount].name,
        (unsigned)sizeof(pets[petCount].name));

    // 동물 종류 선택
    do
    {
        printf("\n동물 종류를 선택하세요.\n\n");

        printf("1. 고양이\n");
        showCat();

        printf("\n2. 강아지\n");
        showDog();

        printf("\n선택: ");
        scanf_s("%d", &typeChoice);

        if (typeChoice != 1 && typeChoice != 2)
        {
            printf("\n잘못된 선택입니다. 다시 입력해 주세요.\n");
        }

    } while (typeChoice != 1 && typeChoice != 2);

    if (typeChoice == 1)
    {
        strcpy_s(pets[petCount].type,
            sizeof(pets[petCount].type), "고양이");
    }
    else
    {
        strcpy_s(pets[petCount].type,
            sizeof(pets[petCount].type), "강아지");
    }

    printf("\n나이: ");
    scanf_s("%d", &pets[petCount].age);

    pets[petCount].feedCount = 0;

    strcpy_s(pets[petCount].health,
        sizeof(pets[petCount].health), "미입력");

    petCount++;

    printf("\n반려동물이 등록되었습니다!\n");
}


// 반려동물 정보 조회
void showPets()
{
    if (petCount == 0)
    {
        printf("\n등록된 반려동물이 없습니다.\n");
        return;
    }

    printf("\n========== 반려동물 목록 ==========\n");

    for (int i = 0; i < petCount; i++)
    {
        printf("\n번호: %d\n\n", i + 1);

        // 동물 종류에 따라 그림 출력
        if (strcmp(pets[i].type, "고양이") == 0)
        {
            showCat();
        }
        else if (strcmp(pets[i].type, "강아지") == 0)
        {
            showDog();
        }

        printf("\n이름: %s\n", pets[i].name);
        printf("종류: %s\n", pets[i].type);
        printf("나이: %d살\n", pets[i].age);
        printf("먹이 횟수: %d회\n", pets[i].feedCount);
        printf("건강 상태: %s\n", pets[i].health);

        printf("\n-----------------------------------\n");
    }
}


// 먹이 주기 기록
void feedPet()
{
    int number;

    showPets();

    if (petCount == 0)
    {
        return;
    }

    printf("\n먹이를 준 반려동물 번호: ");
    scanf_s("%d", &number);

    if (number < 1 || number > petCount)
    {
        printf("잘못된 번호입니다.\n");
        return;
    }

    pets[number - 1].feedCount++;

    printf("\n%s에게 먹이를 주었습니다!\n",
        pets[number - 1].name);

    printf("현재 먹이 횟수: %d회\n",
        pets[number - 1].feedCount);
}


// 건강 상태 입력
void updateHealth()
{
    int number;

    showPets();

    if (petCount == 0)
    {
        return;
    }

    printf("\n건강 상태를 입력할 반려동물 번호: ");
    scanf_s("%d", &number);

    if (number < 1 || number > petCount)
    {
        printf("잘못된 번호입니다.\n");
        return;
    }

    printf("건강 상태 입력: ");
    scanf_s("%99s", pets[number - 1].health,
        (unsigned)sizeof(pets[number - 1].health));

    printf("\n건강 상태가 저장되었습니다.\n");
}


// 다시 진행할지 확인
void askContinue()
{
    int again;

    do
    {
        printf("\n--------------------------\n");
        printf("다시 진행하시겠습니까 ? \n");
        printf("1. 예\n");
        printf("2. 아니요\n");
        printf("--------------------------\n");
        printf("선택: ");

        scanf_s("%d", &again);

        if (again != 1 && again != 2)
        {
            printf("\n잘못된 선택입니다. 다시 입력해 주세요.\n");
        }

    } while (again != 1 && again != 2);

    if (again == 2)
    {
        printf("\n프로그램을 종료합니다.\n");
        exit(0);
    }
}


// 고양이와 강아지 그림 출력
void showPetArt()
{
    printf("\n");
    printf("       /\\_/\\          / \\__\n");
    printf("      ( o.o )        (    @\\___\n");
    printf("       > ^ <          /         O\n");
    printf("                      /   (_____/\n");
    printf("                     /_____/   U\n");

}