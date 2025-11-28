#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct {
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
}Patient;
Patient patients[100];
int patientCount = 0;

void inputPatient(Patient *patient, int *length){
    int size;
    int i,j,k;
    char input[50];
do {
    printf("Nhap vao so benh nhan muon them: ");
    fgets(input,sizeof(input), stdin);
    input[strcspn(input,"\n")] = 0;
    if(strlen(input) == 0) {
        printf("Khong duoc de trong,vui long nhap lai\n");
        continue;
    }
    int valid = 1;
    for(k = 0;input[k]; k++) {
        if(input[k]<'0'||input[k]>'9') {
            valid = 0;
            break;
        }
    }
    size = atoi(input);
        if(size <= 0){
            printf("So luong khong hop le,vui long nhap lai\n");
        } else if(*length + size > 100){
            printf("Khong du cho chua!Chi con %d vi tri\n", 100 - *length);
        } else break;
    }while(1);
    for(i = 0; i < size; i++){
        printf("\nNhap thong tin benh nhan thu %d: ",*length + i + 1);
        do {
            printf("\nNhap ma benh nhan tai day: ");
            fgets(patient[*length + i].cardId, sizeof(patient[*length + i].cardId), stdin);
            patient[*length + i].cardId[strcspn(patient[*length + i].cardId, "\n")] = 0;
            if(size==' '){
        	printf ("Vui long k de trong");
	    	}
              if(strlen(patient[*length + i].cardId) == 0){
                printf("Ma benh nhan khong duoc rong,vui long nhap lai\n");
                continue;
            }
            for(j = 0; j < *length + i; j++){
                if(strcmp(patient[j].cardId, patient[*length + i].cardId) == 0){
                    printf("Ma benh nhan da ton tai,vui long nhap lai\n");
                    break;
                }
            }
            if(j == *length + i){
			    break;
			}
        } while(1);
        
        do {
            printf("\nNhap ten benh nhan tai day: ");
            fgets(patient[*length + i].name, sizeof(patient[*length + i].name), stdin);
            patient[*length + i].name[strcspn(patient[*length + i].name, "\n")] = 0;
            if(strlen(patient[*length + i].name) == 0)
                printf("Ten benh nhan khong duoc rong,vui long nhap lai\n");
            else {
            	break;
		    }
        } while(1);
        do {
            printf("\nNhap so dien thoai cua benh nhan tai day: ");
            fgets(patient[*length + i].phone, sizeof(patient[*length + i].phone), stdin);
            patient[*length + i].phone[strcspn(patient[*length + i].phone, "\n")] = 0;
            if(strlen(patient[*length + i].phone) == 0){
                printf("So dien thoai khong duoc rong, vui long nhap lai\n");
            }
            else{
			    break;
			}
        } while(1);
        do {
            printf("\nNhap cong no cua benh nhan tai day (>0): ");
            scanf("%lf",&patient[*length + i].debt);
            while(getchar() != '\n'); 
            if(patient[*length + i].debt <= 0){
                printf("Cong no phai > 0, vui long nhap lai\n");
            }
            else{
            	break;
			}
        } while(1);
        printf ("Them benh nhan thanh cong!\n");
        patient[*length + i].visitDays = 0;
    }
    *length += size;
}
void updatePatient(Patient *patient, int length){
    char id[10];
    int i;
    printf("Nhap ma benh nhan can cap nhat: "); 
    scanf("%s", id);
    while(getchar() != '\n');
    for(i = 0; i < length; i++){
        if(strcmp(patient[i].cardId, id) == 0){
            printf("Da tim thay benh nhan");
            do {
                printf("\nNhap ten moi: ");
                fgets(patient[i].name, sizeof(patient[i].name), stdin);
                patient[i].name[strcspn(patient[i].name, "\n")] = 0;
                if(strlen(patient[i].name) == 0)
                    printf("Ten khong duoc rong,vui long nhap lai\n");
                else break;
            } while(1);
            do {
                printf("\nNhap so dien thoai moi: ");
                fgets(patient[i].phone, sizeof(patient[i].phone), stdin);
                patient[i].phone[strcspn(patient[i].phone, "\n")] = 0;
                if(strlen(patient[i].phone) == 0)
                    printf("So dien thoai khong duoc rong, vui long nhap lai\n");
                else break;
            } while(1);
            do {
            printf("\nNhap cong no moi (>=0): ");
            scanf("%lf", &patient[i].debt);
            while(getchar() != '\n'); 
            if(patient[i].debt < 0)
                printf("Cong no phai >= 0, vui long nhap lai\n");
            else break;
        } while(1);
            printf("Cap nhat thanh cong!\n");
            return; 
        }
    }
    printf("Khong tim thay benh nhan!!\n");
}
void dischargePatient(Patient *patient, int *length){
    char cardId[10];
    int i,j;
    if(*length==0){
    	printf("Danh sach benh nhan trong!");
    	return;
	}
	do{
    printf("Nhap ma benh nhan can xuat vien: "); 
    fgets(cardId,sizeof(cardId),stdin);
    cardId[strcspn(cardId,"\n")] = 0;
    if(strlen(cardId)==0){  
    	printf("Ma benh nhan khong dc de trong,vui long nhap lai!\n");
    	}
    }while(strlen(cardId)==0);
    for(i = 0; i < *length; i++){
        if(strcmp(patient[i].cardId, cardId) == 0){
            printf("Da tim thay benh nhan\n");
            break;
        }
    }
    if(i==*length){
		printf ("Khong tim thay benh nhan!");
		return;
	}
	if(patient[i].debt>0){
		printf ("Canh bao: Benh nhan van con cong no: %.2lf\n",patient[i].debt);
		printf ("Benh nhan khong the xuat vien\n");
		return;
	}
	for(j=i;j<*length-1;j++){
		patient[j] = patient[j+1];
	}
    (*length)        --;
    printf ("Benh nhan da xuat vien!!\n");
}
void printPatient (Patient *patient,int length){
	int i,k;
	if(length==0){
		printf("Danh sach benh nhan trong!\n");
		return;
	}
	int pageSize = 3;
	int currentPage = 1;
	int totalPages = (length + pageSize - 1) / pageSize;
	char input[20];
	do{
		int start = (currentPage - 1)* pageSize;
		int end = start + pageSize;
		if(end>length){
			end=length; 
		}
		printf ("\n_________________________________ Trang %d / %d ______________________________________\n",currentPage,totalPages);
		printf ("| Ma benh nhan | Ten benh nhan      | So dien thoai  | Cong no | So ngay kham benh |\n");
		for(i=start;i<end;i++){
			printf("| %-12s | %-18s | %-14s |  %.1lf    | %-17d |\n",
			patient[i].cardId,patient[i].name,patient[i].phone,patient[i].debt,patient[i].visitDays);
		}
		printf ("------------------------------------------------------------------------------------\n");
		printf ("\n___________ Chon trang de xem _______\n");
		for (i=1;i<=totalPages;i++){
			printf("| %d:Chon trang %d                     |\n",i,i);
		}
		printf("| 0: Thoat che do xem                |\n ");
		printf("------------------------------------\n");
		
		printf ("Vui long nhap lua chon cua ban:");
		fgets(input,sizeof(input),stdin);
		input[strcspn(input,"\n")]=0;
		
		if(strlen(input)== 0){
			printf("Khong hop le, vui long nhap lai\n");
			continue;
		}
		int valid = 1;
        for(k = 0;input[k]; k++) {
            if(input[k]<'0'||input[k]>'9' ) {
                valid = 0;
                break;
            }
        }
        currentPage = atoi(input);
		if(currentPage ==0){
			break;
		}
		if(currentPage <1 || currentPage > totalPages ){
			printf ("Lua chon khong hop le!Vui long chon lai\n");
			currentPage =1;
		}
	}while(1);
}
void searchPatient(Patient *patient, int length){
    char name[50];
    int i;
    if(length==0){
        printf ("Danh sach benh nhan trong\n");
        return;
    }
    do{
        printf("Nhap ten benh nhan muon tim: ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")]=0;

        if(strlen(name)==0){
            printf("Khong duoc de trong, vui long nhap ten benh nhan can tim\n");
            continue;
        }

        for(i=0;i<strlen(name);i++){
            if(name[i] !=' '){
                break;
            }
        }
        if(i==strlen(name)){
            printf("Khong hop le,vui lng nhap lai!\n");
            continue;
        }
        break;
    }while(1);

    int found = 0;
    for (i=0;i<length;i++){
        if(strstr(patient[i].name,name)!=NULL){
            if(found==0){
                printf("Da tim thay!\n");
                printf ("_____________________________________________________________________________\n");
                printf ("| Ma benh nhan | Ten benh nhan      | So dien thoai  | Cong no | So ngay kham benh |\n");
                printf ("----------------------------------------------------------------------------------\n");
                found = 1;
            }
            printf("| %-12s | %-18s | %-14s | %-10.1lf | %-17d |\n",
            patient[i].cardId,patient[i].name,patient[i].phone,patient[i].debt,patient[i].visitDays);
        }
    }
    if(found){
        printf ("-----------------------------------------------------------------------------------\n");
    }
    else{
        printf("Khong tim thay benh nhan trong danh sach!\n");
    }
}
void sortPatient(Patient *patient, int *length){
	int i, j;
    if(*length == 0){ 
        printf("Danh sach benh nhan trong!\n");
        return;
    }
    char input[10];
    do{
        printf("____Chon kieu sap xep theo cong no(debt)_____\n");
        printf("|  1. Tang dan                              |\n");
        printf("|  2. Giam dan                              |\n");
        printf("--------------------------------------------\n");
        printf("Nhap lua chon (1 hoac 2): ");
        fgets(input,sizeof(input),stdin);
        input[strcspn(input,"\n")] = 0;
        if(strlen(input) == 0){
            printf("Khong duoc de trong,vui long nhap lai!\n");
            continue;
        }
        if (input[0] == '1' || input[0] == '2') { 
            if (input[0] == '1') {
                for(i = 0; i < *length - 1; i++) { 
                    for(j = 0; j < *length - 1 - i; j++) {
                        if(patient[j].debt > patient[j+1].debt) { 
                            Patient temp = patient[j];
                            patient[j] = patient[j+1];
                            patient[j+1] = temp;
                        }
                    }
                }
            } else {
                for(i = 0; i < *length - 1; i++){ 
                    for(j = 0; j < *length - 1 - i; j++){
                        if(patient[j].debt < patient[j+1].debt){
                            Patient temp = patient[j];
                            patient[j] = patient[j+1];
                            patient[j+1] = temp;
                        }
                    }
                }
            }
            printf("Danh sach benh nhan sau khi sap xep:\n");
            printf("_____________________________________________________________________________\n");
            printf("| Ma benh nhan | Ten benh nhan      | So dien thoai  | Cong no | So ngay kham benh |\n");
            printf("----------------------------------------------------------------------------------\n");
            for(i=0; i<*length; i++){ 
                printf("| %-12s | %-18s | %-14s | %-10.1lf | %-17d |\n",
                    patient[i].cardId, patient[i].name, patient[i].phone,
                    patient[i].debt, patient[i].visitDays);
            }
            printf("-----------------------------------------------------------------------------------\n");
            break; 
        }
        else{
            printf("Lua chon khong hop le! Vui long nhap 1 hoac 2\n");
        }
    }while(1);
}

int main(){
	int choice = 0;
	char buffer[100];
    int length = 0;
    do{
        printf("\n___________________MENU_______________________\n");
        printf("| %-44s|\n","1. Tiep nhan benh nhan");
        printf("| %-44s|\n","2. Cap nhat thong tin benh nhan");
        printf("| %-44s|\n","3. Xuat vien");
        printf("| %-44s|\n","4. Hien thi danh sach benh nhan");
        printf("| %-44s|\n","5. Tim kiem benh nhan");
        printf("| %-44s|\n","6. Sap xep danh sach benh nhan");
        printf("| %-44s|\n","7. Ghi nhan kham benh");
        printf("| %-44s|\n","8. Xem lich su kham benh");
        printf("| %-44s|\n","9. Thoat chuong trinh");
        printf("-----------------------------------------------\n");
        while(1){
        printf("Moi nhap vao lua chon cua ban: ");
    	if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        break;
    	}
    	if (strcmp(buffer,"\n") == 0) {
        printf("Khong duoc de trong!Vui long nhap so(1-9)\n");
        continue;
    	}
    	if (sscanf(buffer,"%d",&choice) == 1) {
        	if (choice >= 1 && choice <= 9) {
            break;//VALID
        	} else {
            printf("So nhap vao can trong khoang tu 1-9\n");
        	}
        // Truong hop nhat ky tu dac biet hoac chu cai
    	} else {
        printf("Vui long nhap vao chu so!\n");
    	}
		}
        switch(choice){
            case 1:{
			    inputPatient(patients,&length); 
			    break;
	    	}
            case 2:{
			    updatePatient(patients,length); 
				break;
			}
            case 3:{
            	dischargePatient(patients,&length);
				break;
			}   
            case 4:{
            	printPatient(patients,length);
				break;
			}
            case 5:{
            	searchPatient(patients,length);
				break;
			}
            case 6:{
            	sortPatient(patients,&length);
				break;
			}
            case 7:{
				break;
			}
            case 8:{
				break;
			}
            case 9:{
            	printf("gb");
				break;
			}
            default: 
			    printf("Lua chon khong hop le,vui long chon tu 1-9 \n");
        }
    } while(choice != 9);
    return 0;
}

