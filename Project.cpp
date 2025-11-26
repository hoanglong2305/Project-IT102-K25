#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

struct Material{
	char matId[10]; //ma vat tu
	char name[50]; //ten vat tu
	char unit[10]; //don vi vat tu
	int qty; //so luong ton kho
	int status; //trang thai(1 con su dung, 0 het han)
};

struct Transaction{
	char transId[20]; //Ma giao dich(sinh ngau nhien hoac tu tang)
	char matId[10]; //ma vat tu
	char type[5]; //kieu xuat nhap(IN = nhap / OUT = xuat)
	char date[15]; //thoi gian giao dich
};

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int isDuplicateId(struct Material materials[], int length, char matId[]){
	for(int i = 0; i < length; i++){
		if(strcmp(materials[i].matId, matId) == 0){
			return 1;
		}
	}
	return 0;
}

int checkInvalidInput(char *s){
	if(strlen(s) == 0){
		return 1;
	}
	for (int i = 0; s[i] != '\0'; i++) {
        if (!isspace(s[i])) { 
            return 0;
        }
    }
	return 1;
}


void displayMat(struct Material Mat){
    printf("\n Ma vat tu: %s", Mat.matId);
    printf("\n Ten vat tu: %s", Mat.name);
    printf("\n Don vi: %s", Mat.unit);
    printf("\n So luong ton kho: %d", Mat.qty);
}

void addMat(struct Material materials[], int *count){
	struct Material newMaterial;
	
	int index;
	int currentIndex = *count;
	
	printf("Nhap so luong vat tu can them: ");
	if (scanf("%d",&index) != 1 || index <= 0) {
		printf("So luong vat tu can them khong hop le. Khong thuc hien them.\n");
		clearBuffer();
		return;
	}
	clearBuffer();
	
	for(int i = 0 ; i < index ; i++){
		int pos = currentIndex + i;
		
		printf("\n-----Vat tu thu %d-----\n",pos + 1);
	
	do {
        printf("Nhap ma vat tu (matId): ");
        fgets(newMaterial.matId, sizeof(newMaterial.matId), stdin);
        newMaterial.matId[strcspn(newMaterial.matId,"\n")] = 0;
        
        int isDuplicate = isDuplicateId(materials, *count, newMaterial.matId);

        if (checkInvalidInput(newMaterial.matId) == 1) {
            printf("Ma vat tu khong duoc de trong hoac chi chua khoang trang. Vui long nhap lai.\n");
        } 
        else if (isDuplicate) {
            printf("Ma vat tu '%s' da ton tai. Vui long nhap ma khac.\n", newMaterial.matId);
        } 
        else {
            break;
        }
    } while(1);
    
	do {
        printf("Nhap ten vat tu: ");
        fgets(newMaterial.name, sizeof(newMaterial.name), stdin);
        newMaterial.name[strcspn(newMaterial.name,"\n")] = 0;

        if (checkInvalidInput(newMaterial.name) == 1) {
            printf("Ten vat tu khong duoc de trong hoac chi chua khoang trang. Vui long nhap lai.\n");
        } else {
            break;
        }
    } while(1);
	
	do {
        printf("Nhap don vi vat tu: ");
        fgets(newMaterial.unit, sizeof(newMaterial.unit), stdin);
        newMaterial.unit[strcspn(newMaterial.unit,"\n")] = 0;

        if (checkInvalidInput(newMaterial.unit) == 1) {
            printf("Don vi vat tu khong duoc de trong hoac chi chua khoang trang. Vui long nhap lai.\n");
        } else {
            break;
        }
    } while(1);
	
	do {
	printf("Nhap so luong ton kho (qty >= 0): ");
	if(scanf("%d",&newMaterial.qty) == 1 && newMaterial.qty >= 0){
		clearBuffer();
		break;
    }else{
		printf("So luong ton kho khong hop le. Vui long nhap so nguyen >= 0.\n");
		clearBuffer();
	}
	}while(1);
	
	newMaterial.status = 1;
	printf("Trang thai khoi tao: Active (status = %d).\n", newMaterial.status);
	
	materials[*count] = newMaterial;
	(*count)++;
}
}

void updateMat(struct Material materials[], int count){
    char searchId[10];
    int foundIndex = -1;
    int i;

    printf("\n__________CAP NHAT THONG TIN VAT TU__________\n");
    
    printf("Nhap ma cua vat tu ban muon cap nhat: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = 0;

    for (i = 0; i < count; i++) {
        if (strcmp(materials[i].matId, searchId) == 0 && materials[i].status == 1) { 
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("\nKhong tim thay vat tu co ma '%s' hoac vat tu da bi vo hieu hoa (Inactive)!\n", searchId);
        return;
    }

    printf("\n--- Bat dau cap nhat thong tin cho vat tu co ma: %s ---\n", materials[foundIndex].matId);


    do {
        printf("Nhap ten vat tu moi: ");
        fgets(materials[foundIndex].name, sizeof(materials[foundIndex].name), stdin);
        materials[foundIndex].name[strcspn(materials[foundIndex].name, "\n")] = 0;

        if (checkInvalidInput(materials[foundIndex].name) == 1) {
            printf("Ten vat tu khong duoc de trong hoac chi chua khoang trang. Vui long nhap lai.\n");
        } else {
            break;
        }
    } while(1);

    do {
        printf("Nhap don vi vat tu moi: ");
        fgets(materials[foundIndex].unit, sizeof(materials[foundIndex].unit), stdin);
        materials[foundIndex].unit[strcspn(materials[foundIndex].unit, "\n")] = 0;

        if (checkInvalidInput(materials[foundIndex].unit) == 1) {
            printf("Don vi vat tu khong duoc de trong hoac chi chua khoang trang. Vui long nhap lai.\n");
        } else {
            break;
        }
    } while(1);

	int newQty;
	do {
	printf("Nhap so luong ton kho moi(qty >= 0): ");
	if(scanf("%d", &newQty) == 1 && newQty >= 0) {
		materials[foundIndex].qty = newQty;
		clearBuffer();
		break;
    } else {
		printf("So luong ton kho khong hop le. Vui long nhap so nguyen >= 0.\n");
		clearBuffer();
    }
	} while(1);

    printf("\n Cap nhat thong tin vat tu co ma %s thanh cong!\n", materials[foundIndex].matId);
}

void manageStatus(struct Material materials[], int count) {
    char searchId[10];
    int foundIndex = -1;
    
    printf("\n__________QUAN LY TRANG THAI VAT TU (KHOA)__________\n");
    printf("Nhap ma vat tu ban muon khoa/xoa: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(materials[i].matId, searchId) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("\nLoi: Khong tim thay vat tu co ma '%s'.\n", searchId);
        return;
    }

    if (materials[foundIndex].status == 0) {
        printf("\nVat tu co ma %s da bi khoa (status = 0) tu truoc.\n", materials[foundIndex].matId);
    } else {
        materials[foundIndex].status = 0;
        printf("\nThanh cong! Vat tu co ma %s da duoc khoa/vo hieu hoa (status = 0).\n", materials[foundIndex].matId);
        printf("Vat tu nay khong the thuc hien giao dich xuat/nhap.\n");
    }
}


void searchMat(struct Material materials[], int length){
    int choice;
    char searchKey[50];
    int foundCount = 0;

    printf("\n__________TIM KIEM VAT TU__________\n");
    printf("Ban muon tim kiem theo tieu chi nao?\n");
    printf("1. Ma vat tu (ID - chinh xac)\n");
    printf("2. Ten vat tu (Name - gan dung)\n");
    printf("Lua chon cua ban: ");
    
    if(scanf("%d", &choice) != 1){
        printf("Lua chon khong hop le.\n");
        clearBuffer();
        return;
    }
    clearBuffer();

    printf("Nhap tu khoa can tim kiem: ");
    fgets(searchKey, sizeof(searchKey), stdin);
    searchKey[strcspn(searchKey, "\n")] = 0;
    
    if (checkInvalidInput(searchKey) == 1) {
        printf("Tu khoa khong duoc de trong.\n");
        return;
    }

    printf("\n--- Ket qua tim kiem ---\n");
    for(int i = 0; i < length; i++){
        if(materials[i].status == 1){ 
            if(choice == 1){
                if(strcmp(searchKey, materials[i].matId) == 0){
                    displayMat(materials[i]);
                    foundCount++;
                }
            } else if(choice == 2){
                if(strstr(materials[i].name, searchKey) != NULL){
                    displayMat(materials[i]);
                    foundCount++;
                }
            }
        }
    }
    
    if(foundCount == 0){
        printf("Khong tim thay vat tu nao phu hop voi tu khoa '%s'.\n", searchKey);
    }
    printf("\n");
}
int main(){
	struct Material materials[100]; 
	
	int choice;
	int currentSize = 0;
	
	do{
		printf("\n*******************MENU***********************");
		printf("\n1.Them ma hang moi");
		printf("\n2.Cap nhat thong tin");
		printf("\n3.Quan li trang thai(Khoa/Xoa)");
		printf("\n4.Tra cuu(tim kiem)");
		printf("\n5.Danh sach phan trang");
		printf("\n6.Sap xep danh sach");
		printf("\n7.Giao dich xuat/nhap vat tu");
		printf("\n8.Lich su xuat/nhap");
		printf("\n9.Thoat");
		
		printf("\nLua chon cua ban: ");
		if(scanf("%d",&choice) != 1){
            while(getchar() != '\n');
            choice = 0;
        }else{
            getchar();
        }
		
		switch(choice){
			case 1:
				addMat(materials,&currentSize);
				break;
			case 2:
				updateMat(materials,currentSize);
				break;
			case 3:
				manageStatus(materials,currentSize);
				break;
			case 4:
				searchMat(materials,currentSize);
				break;
			case 5:
				break;
			case 6:
				break;
			case 7:
				break;
			case 8:
				break;
			case 9:
				printf("Chuong trinh ket thuc\n");
				return 0;
			default:
				printf("Vui long chi nhap tu 1 den 9\n");
		}
	}while(1);
	
	return 0;
}
