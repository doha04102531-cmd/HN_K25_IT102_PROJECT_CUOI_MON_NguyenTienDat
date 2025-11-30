	#include<stdio.h> 
#include <stdlib.h>           
#include<math.h>             
#include <string.h>         
#include <ctype.h>       
#define ITEMS_PER_PAGE 3
#define MAX_ROOM 100    
#define MAX_BOOK 200    


typedef struct Room{
	char room[5];  
	int type;    
	double price;   
	int status;     
}Room;


typedef struct Booking{
	char bookId[20], roomId[5], customerName[50],checkIndate[20];
	double totalCost;
	int days;

}Booking;


Room rooms[MAX_ROOM];
Booking bookings[MAX_BOOK];


int roomCount = 0;
int bookCount = 0;


void addRoom();
void updateRoom();
void maintenanceRoom();
void displayRoom();
void searchRoom();
void sortRoom();
void checkinRoom();
void historyRoom();
int findRoom(char id[]);


//==========================================
void pauseScreen(){
	printf("===   Nhan Enter de tiep tuc   ===");
	getchar();
}

//============================================
int hasSpace(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') return 1; 
    }
    return 0; 
}
//============================================
int isLeapYear(int year){
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
 
int validateDate(char str[]){
    int day, month, year;
    if(sscanf(str, "%2d/%2d/%4d", &day, &month, &year) != 3){
    	return 0;
	} 

    if(month < 1 || month > 12){
		return 0;
	} 

    int maxDay = 31;
    if(month == 2){
        maxDay = isLeapYear(year) ? 29 : 28;
    } else if(month==4 || month==6 || month==9 || month==11){
        maxDay = 30;
    }

    if(day < 1 || day > maxDay) return 0;

    return 1;

}
int main(){
	int choose;
	char nhap[10];
		Room temp[] = {
    	{"1",1,100000,1},
    	{"2",2,200000,0},
    	{"3",1,300000,0},
    	{"4",2,400000,1},
    	{"5",1,500000,0},
    	{"6",2,600000,0},
    	{"7",1,700000,1},
    	{"8",1,800000,0},
    	{"9",1,900000,2},
    	{"10",2,1000000,1},
    	{"11",2,1100000,2},
    	{"12",1,1200000,1},
	};

roomCount = sizeof(temp) / sizeof(Room);

for (int i = 0; i < roomCount; i++) {
    rooms[i] = temp[i];   
}
								 		
	while(1){
	printf("--------------------------------");
	printf("\n|       QUAN LY KHACH SAN      |");
	printf("\n--------------------------------\n");
	printf("|1.Them phong moi              |");
	printf("\n|2.Cap nhat phong              |");
	printf("\n|3.Bao tri phong               |");
	printf("\n|4.Hien thi danh sach          |");
	printf("\n|5.Tim kiem                    |");
	printf("\n|6.Sap xep danh sach phong     |");
	printf("\n|7.Check-in                    |");
	printf("\n|8.Lich su thue                |");
	printf("\n|9.Thoat                       |");
	printf("\n--------------------------------\n");
	printf("\nHay chon chuc nang: ");
	fgets(nhap,sizeof(nhap),stdin);
	nhap[strcspn(nhap,"\n")]='\0';  
	choose=atoi(nhap);     
	system("cls");     

	
	switch(choose){
		case 1: 
			addRoom();
			pauseScreen();
			system("cls");
		break;

		case 2:
			updateRoom(); 
			pauseScreen();
			system("cls");
		break;

		case 3: 
			maintenanceRoom();
			pauseScreen();
			system("cls"); 
		break;

		case 4: 
			displayRoom(); 
			pauseScreen();
			system("cls");
		break;

		case 5: 
			searchRoom();
		break;

		case 6: 
			sortRoom(); 
		break;

		case 7: 	
			checkinRoom(); 
		break;

		case 8: 
			historyRoom(); 
		break;

		case 9: 
			printf("------------------------------------\n");
			printf("---      Thoat chuong trinh!     ---\n"); 
			printf("------------------------------------");
		return 0;


		default:
			printf("==============================================\n");			
			printf("===        Vui long nhap lai(1-9)!         ===\n");	
			printf("==============================================\n"); 	

}
}
}

int findRoom(char id[]){
    for(int i = 0; i < roomCount; i++){
        if(strcmp(rooms[i].room, id) == 0)   
            return i;                       
    }
    return -1;   
}




void addRoom(){

	Room r;
	printf("Hay nhap so phong: ");
	fgets(r.room, sizeof(r.room), stdin);        
	r.room[strcspn(r.room, "\n")] = '\0';         

	if(strlen(r.room) == 0){                     
		printf("===   So phong khong duoc de trong!   ===\n");
		return;
	}
	
	if(findRoom(r.room) != -1){              
		printf("\n===   Phong %s da ton tai!   ===\n", r.room);
		return;
	}
	
	
	
	
	//=================Loai phong===================
	char typeInput[5];
	printf("Hay nhap loai phong (1-Don, 2-Doi): ");
	fgets(typeInput, sizeof(typeInput), stdin);
	typeInput[strcspn(typeInput, "\n")] = '\0';


	if(typeInput[0] == '\0'){
    printf("===  Khong duoc de trong!  ===\n");
    return;
}
	int temp=atoi(typeInput);
	if(temp!= 1 && temp!= 2){
    printf("===  Loai phong phai la 1 hoac 2!  ===\n");
    return;
}

r.type = temp;





//===============Gia phong================
	char priceInput[100];
	printf("Hay nhap gia phong: ");
	fgets(priceInput,sizeof(priceInput),stdin);
	priceInput[strcspn(priceInput,"\n")]='\0';
	
	if(priceInput[0]=='\0'){
	printf("===  Khong duoc de trong!  ===\n");
    return;
	}
	int temp2=atoi(priceInput);
	if(temp2 <= 0){                             
		printf("===   Gia phong phai > 0!   ===\n");
		return;
	}
	r.price = temp2;
	r.status = 0;     

	rooms[roomCount] = r;   
	roomCount++;            

	printf("===   Them phong thanh cong! Phong %s da duoc tao.   ===\n", r.room);

}




// ====================== Cap Nhat Phong ======================
void updateRoom(){
	char id[5];
	printf("Nhap so phong can cap nhat: ");
	fgets(id, sizeof(id), stdin);
	id[strcspn(id, "\n")] = '\0';

	int flag = findRoom(id);      // Tim phong
	if(flag == -1){
		printf("===   Khong tim thay phong %s   ===\n", id);
		return;
	}

	printf("Nhap loai moi (1-Don, 2-Doi): ");
	scanf("%d", &rooms[flag].type); 
	getchar();

	if(rooms[flag].type != 1 && rooms[flag].type != 2){
		printf("===   Loai phong chi duoc 1 hoac 2!   ===\n");
		return;
	}

	printf("Nhap gia moi: ");
	scanf("%lf", &rooms[flag].price);
	getchar();

	if(rooms[flag].price <= 0){
		printf("===   Gia phong phai > 0!   ===\n");
		return;
	}
	int newStatus;
	printf("Nhap trang thai phong: "); 
	scanf("%d",&newStatus);
	getchar();

	if(newStatus < 0 || newStatus > 2){ 
        printf("===   Trang thai khong hop le!   ===\n");
        return;
    }

	rooms[flag].status = newStatus;      

	printf("===   Cap nhat phong %s thanh cong!   ===\n", id);
}





// ====================== Bao Tri ======================
void maintenanceRoom(){
	char id[5];
	printf("Nhap so phong can bao tri: ");
	fgets(id, sizeof(id), stdin);
	id[strcspn(id, "\n")] = '\0';

	int flag = findRoom(id);
	if(flag == -1){
		printf("===   Khong tim thay phong %s   ===\n", id);
		return;
	}

	if(rooms[flag].status == 1){
		printf("===   Phong %s dang co khach, khong the bao tri!   ===\n", id);
		return;
	}

	if(rooms[flag].status == 2){
        printf("===   Phong %s da dang bao tri! Vui long nhap lai.   ===\n", id);
        return;
    }

	rooms[flag].status = 2;     

	printf("===   Da dua phong %s vao trang thai bao tri.   ===\n", id);
}





// ====================== Hien Thi ======================
void displayRoom() {
    if (roomCount == 0) {
        printf("Danh sach phong hien tai trong! Vui long them phong truoc.\n");
        return;
    }

    int totalPage = (roomCount + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE; // tính tổng số trang 
    int page = 1; //mặc định đang đứng ở page 1

    while (1) {
        int start = (page - 1) * ITEMS_PER_PAGE;//Ex:số phòng in ở mỗi page
        int end = start + ITEMS_PER_PAGE;
        if (end > roomCount) end = roomCount; // tránh in vượt số phòng
 

       
        printf("  ------------------------------------------------------------\n");
        printf("  |                   ===== DANH SACH PHONG =====            |\n");
        printf("  ------------------------------------------------------------\n");
        printf("  | %-6s   | %-10s   | %-12s   | %-12s  |       \n", "So P", "Loai", "Gia(VND)", "Trang Thai" );
        printf("  ------------------------------------------------------------\n");

      
        for (int i = start; i < end; i++) {
            char typeRoom[30];
            char statusRoom[40];

           
            if (rooms[i].type == 1) 
				strcpy(typeRoom, "Don");
            else if (rooms[i].type == 2) 
				strcpy(typeRoom, "Doi");
            else 
				strcpy(typeRoom, "Khac");

          
            if (rooms[i].status == 0) 
				strcpy(statusRoom, "Trong");
            else if (rooms[i].status == 1) 
				strcpy(statusRoom, "Co khach");
            else if (rooms[i].status == 2) 
				strcpy(statusRoom, "Bao tri");
            else 
				strcpy(statusRoom, "Khac");

            printf("  | %-6s   | %-10s   |  %-12.2lf  | %-12s  |\n",
                   rooms[i].room, typeRoom, rooms[i].price, statusRoom);
        }

        printf("  ------------------------------------------------------------\n");
        printf("Trang %d/%d\n", page, totalPage);

     
        printf("[T] Trang Truoc  [S] Trang Sau  [E] Exit    [N] Trang muon den\n");
        printf("Nhap lua chon: ");
        char choice;
        scanf(" %c", &choice);
        getchar();
        choice = toupper(choice);//chuyển ký tự nhập vào thành chữ in hoa
		system("cls");
		
        if (choice == 'S') {
            if (page < totalPage) 
			page++;
        else printf("Ban dang o trang cuoi!\n");
        } else if (choice == 'T') {
            if (page > 1) 
			page--;
            else printf("Ban dang o trang dau!\n");
        }
        else if (choice == 'N') {
    	int goToPage;
    	printf("Nhap vao trang muon den (1 - %d): ", totalPage);
    	scanf("%d", &goToPage);
    	getchar();
    	if (goToPage >= 1 && goToPage <= totalPage) {
        page = goToPage;
    } else {
        printf("So trang khong hop le!\n");
        getchar();
    }
} 
		else if (choice == 'E') {
            break; 
        } else {
            printf("Vui long nhap T, S hoac E!\n");
        }
    }
}







// ====================== Tim Kiem Phong Trong  ======================
void searchRoom(){
	int t;

	printf("Loai phong can tim (1-Don, 2-Doi): ");
	scanf("%d", &t); 
	getchar();

	if(t != 1 && t != 2){
		printf("===   Loai phong khong hop le!   ===\n");
		return;
	}

	int find = 0;
	printf("---------------------------------------------\n");

	for(int i = 0; i < roomCount; i++){
		if(rooms[i].type == t && rooms[i].status == 0){   //các phòng có status=0 và type=1,2 thì in ra
			
			printf("=     Phong trong: %s    |-|    Gia %.2lf     =   \n", rooms[i].room, rooms[i].price);
			printf("---------------------------------------------\n");
			find = 1;
		}
	}

	if(!find){
		printf("Khong co phong trong loai %d!\n", t);
	}
	
}





// ====================== Sap xep phong trong theo loai ======================
void sortRoom() {
   
   for(int i = 0; i < roomCount - 1; i++){
        for(int j = i+1; j < roomCount; j++){
            if(rooms[i].price < rooms[j].price){
                Room tmp = rooms[i];
                rooms[i] = rooms[j];
                rooms[j] = tmp;
            }
        }
    }
    printf("===   Da sap xep!   ===\n");
    
    displayRoom();
    }

    
 





// ====================== CHECK IN ======================
void checkinRoom(){
	char id[5];
    Booking b;
	char dateInput[50];
	char daysInput[50];
	
    printf("Nhap phong muon check-in: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
	if (hasSpace(id)) {
    printf("===   Phong khong duoc chua khoang trang!   ===\n");
    return;
}
	
    int found = findRoom(id);
    if(found == -1){
        printf("===   Khong tim thay phong!   ===!\n");
        return;
    }
    if(rooms[found].status != 0){
        printf("===   Phong %s da co khach!   ===\n",id);
        return;
    }

    strcpy(b.roomId, id);

    printf("Nhap ma booking: ");
    fgets(b.bookId, sizeof(b.bookId), stdin);
    b.bookId[strcspn(b.bookId, "\n")] = '\0';
    if(strlen(b.bookId) == 0 ){                                          
    	printf("===   Khong duoc de trong!   ===\n");
    	return;
}
	if (hasSpace(b.bookId)) {
    printf("===   Khong duoc chua khoang trang!   ===\n");
    return;
}
    printf("Nhap ten khach: ");
    fgets(b.customerName, sizeof(b.customerName), stdin);
    b.customerName[strcspn(b.customerName, "\n")] = '\0';
    if(strlen(b.customerName) == 0 ){                                          
    	printf("===   Khong duoc de trong!   ===\n");
    	return;
}
	

    printf("Nhap so ngay o: ");
    fgets(daysInput, sizeof(daysInput), stdin);
    daysInput[strcspn(daysInput, "\n")] = '\0';
    if(strlen(daysInput) == 0 ){                                          
    	printf("===   Khong duoc de trong!   ===\n");
    	return;
}
    	
    if(hasSpace(daysInput)){
        printf("===   Khong duoc chua khoang trang!   ===\n");
        return;
    }
	
	b.days=atoi(daysInput);
	
   	if(b.days <= 0){
        printf("===   So ngay o phai lon hon 0!   ===\n");
        return;
}
  
	printf("Nhap ngay nhan phong (DD/MM/YYYY): ");
	fgets(dateInput, sizeof(dateInput), stdin);
	dateInput[strcspn(dateInput, "\n")] = '\0';
	if(strlen(dateInput) == 0){
    printf("===   Ngay nhan phong khong duoc de trong!   ===\n");
    return;
}

	if(!validateDate(dateInput)){
    printf("===   Ngay nhan phong phai dung dinh dang DD/MM/YYYY va hop le!   ===\n");
    return;
}
	strcpy(b.checkIndate, dateInput);
	b.totalCost = rooms[found].price * b.days;

    bookings[bookCount++] = b;
    rooms[found].status = 1;
   
	   
  
    printf("========                    Check-in thanh cong!            ========\n");
    printf("=============                 HOA DON CHI TIET         =============\n\n");
    printf("-------------------------------------------------------------------\n");
    printf("|    Phong: %s \n", b.roomId);
    printf("-------------------------------------------------------------------\n");
    printf("|      Khach: %s \n", b.customerName);
    printf("-------------------------------------------------------------------\n");
    printf("|         Ngay nhan: %s\n", dateInput);
    printf("-------------------------------------------------------------------\n");
    printf("|            So ngay: %d \n", b.days);
    printf("-------------------------------------------------------------------\n");
    printf("|               Tong tien: %.2lf VND \n\n", b.totalCost);
    printf("                     THANK YOU VERY MUCH!!!!!!\n");
 
}
    
    
    

    






// ====================== LICH SU ======================
void historyRoom(){ 
    char id[5];
    printf("Nhap so phong can xem lich su: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';

    int tim = findRoom(id);  
    if(tim == -1){
        printf("===   Khong tim thay phong %s!   ===\n", id);
        return;
    }

  	int stt = 1;
    int found = 0;

    printf("\n===                         LICH SU THUE PHONG %s                             ===\n", id);
    printf("--------------------------------------------------------------------------------\n");
    printf("| %-4s | %-10s | %-15s | %-10s | %-5s |\n", "STT", "BookID", "Khach", "Ngay nhan", "Ngay");
    printf("--------------------------------------------------------------------------------\n");

     
    for(int i = 0; i < bookCount; i++){
        if(strcmp(bookings[i].roomId, id) == 0){
            printf("| %-4d | %-10s | %-15s | %-10s | %-5d |\n",stt++,bookings[i].bookId,bookings[i].customerName,bookings[i].checkIndate,bookings[i].days);
            found = 1;
        }
    }

    	if(!found){
        printf("===                    Phong %s chua tung co khach thue!                      ===\n", id);
    }
    

    printf("--------------------------------------------------------------------------------\n");
}

