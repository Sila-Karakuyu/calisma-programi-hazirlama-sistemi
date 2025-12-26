#include <stdio.h>
#include <stdlib.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

#include <stdio.h>
#include <string.h>

void kayitol();
void girisyap();
void verigir(char dosyaadi[],char baslik[],char orn[]);
void planhazirla();
void baslikYaz();
void plansifirla();

int main(int argc, char *argv[]) 
{
	int secim1=0,secim2=0;
	
	printf("=======================================\n           CALISMA PROGRAMI\n=======================================\n");
	
	printf("1- Kayit ol\n2- Giris yap\nSecim yapiniz : ");
	scanf("%d",&secim1);
	getchar();
	
	if (secim1==1)
	{
		printf("\n<--- KAYIT OL --->");
		kayitol();
		plansifirla();
	}
	else if (secim1==2)
	{
		printf("\n<--- GIRIS YAP --->");
		girisyap();
	}
	else
	{
		printf("Yanlis bir secim yaptiniz.");
	}
	baslikYaz();
	
	while(1)
	{
		printf("\n1- Ders programini gir\n2- Sinav tarihlerini gir\n3- Kurslarini gir\n4- Topluluk etkinliklerini gir");
		printf("\n5- Hedef gir\n6- Calisma programini hazirla\n7-Programi sifirla\n8-Cikis yap\nSecim yapiniz : ");
		scanf("%d",&secim2);
		getchar();
		
		if(secim2==1)
		{
			verigir("dersprogram.txt","Ders Programi","(orn: algoritma, carsamba, 09:30-12:15)");
		}
		else if(secim2==2)
		{
			verigir("sinavtarih.txt","Sinav Takvimi","(orn: algoritma, 13.11.2025, 14:00)");
		}
		else if(secim2==3)
		{
			verigir("kurs.txt","Kurslar","(orn: ingilizce, cumartesi, 10:30-12:30)");
		}
		else if(secim2==4)
		{
		    verigir("etkinlik.txt","Topluluk Etkinlikleri","(orn: CS, 30.10.2025, 17:30)");
		}
		else if(secim2==5)
		{
			verigir("hedef.txt","Hedefler","");
		}
		else if(secim2==6)
		{
			planhazirla();
		}
		else if(secim2==7)
		{
			plansifirla();
		    printf("\nTum plan sifirlandi. Yeniden girebilirsiniz.\n");
		}
		else if(secim2==8)
		{
			printf("\nCikis basarili.");
			break;
		}
		else
		{
			printf("Yanlis bir secim yaptiniz.");
		}
	}

	return 0;
}

void kayitol()
{
	int i=0;
	char isim[30];
	char soyisim[30];
	int sifre;
	
	printf("\nIsminizi giriniz : ");
	fgets(isim,30,stdin);
	for(i=0; i<strlen(isim) ; i++)
		{
		    if(isim[i] == '\n')
		    {
		    	isim[i] = '\0';
		        break;
		    }
		}
	
	printf("Soyisminizi giriniz : ");
	fgets(soyisim,30,stdin);
	for(i=0; i<strlen(soyisim) ; i++)
		{
		    if(soyisim[i] == '\n')
		    {
		    	soyisim[i] = '\0';
		        break;
		    }
		}
	
	printf("Sifre giriniz : ");
	scanf("%d",&sifre);
	getchar();
	
	FILE *dosya;
	dosya = fopen("kayit.txt","w");
	fprintf(dosya,"%s %s %d", isim, soyisim, sifre);
	fclose(dosya);
	
	printf("Kaydiniz basarili.\n");
	printf("\n<--- GIRIS YAP --->");
	girisyap();
}

void girisyap()
{
	int i=0;
	char isim[30];
	char soyisim[30];
	int sifre;
	char gisim[30];
	char gsoyisim[30];
	int gsifre;
	
	FILE *dosya;
	dosya = fopen("kayit.txt","r");
	
	if (dosya == NULL)
	{
		printf("Kayit bulunamadi.\n");
		kayitol();
		return;
	}
	else
	{
		fscanf(dosya,"%s %s %d", isim, soyisim, &sifre);
		fclose(dosya);
		
		printf("\nIsminizi giriniz : ");
		fgets(gisim,30,stdin);
		for(i=0; i<strlen(gisim) ; i++)
		{
		    if(gisim[i] == '\n')
		    {
		    	gisim[i] = '\0';
		        break;
		    }
		}
		
		printf("Soyisminizi giriniz : ");
		fgets(gsoyisim,30,stdin);
		for(i=0; i<strlen(gsoyisim) ; i++)
		{
		    if(gsoyisim[i] == '\n')
		    {
		    	gsoyisim[i] = '\0';
		        break;
		    }
		}
		
		printf("Sifre giriniz : ");
		scanf("%d",&gsifre);
		
		if(strcmp(gisim,isim)==0 && strcmp(gsoyisim,soyisim)==0 && gsifre==sifre)
		{
			printf("Giris basarili.\n");
		}
		else
		{
			printf("Giris basarisiz.\n");
			getchar();
			girisyap();
		}
	}
}

void verigir(char dosyaadi[],char baslik[],char orn[])
{
	FILE *dosya;
   	dosya = fopen(dosyaadi,"a");
    char metin[200];
    
    printf("\n%s giriniz %s : ", baslik,orn);
    fgets(metin,200,stdin);
    int i;
	for(i=0; i<strlen(metin) ; i++)
	{
	    if(metin[i] == '\n')
	    {
	    	metin[i] = '\0';
	        break;
	    }
	}

    fprintf(dosya,"%s\n", metin);
    fclose(dosya);

    printf("Bilgi kaydedildi.\n");
}

void baslikYaz()
{
    char dosyalar[5][20]={"dersprogram.txt","sinavtarih.txt","kurs.txt","etkinlik.txt","hedef.txt"};
	char basliklar[5][30]={"Ders Programi","Sinav Takvimi","Kurslar","Topluluk Etkinlikleri","Hedefler"};
    int i;
    FILE *dosya;

    for(i = 0; i < 5; i++)
    {
    	dosya = fopen(dosyalar[i], "r");
    	if(dosya==NULL)
    	{
    		dosya = fopen(dosyalar[i], "a");
    		fprintf(dosya, "--- %s ---\n",basliklar[i]);
	    	fclose(dosya);
		}
		else
		{
			fclose(dosya);
		}
	}
}

void planhazirla()
{
	char dosyalar[5][20]={"dersprogram.txt","sinavtarih.txt","kurs.txt","etkinlik.txt","hedef.txt"};
	int i=0;
	char c;

    printf("\n<--- CALISMA PROGRAMI --->\n");

    for(i = 0; i < 5; i++)
    {
        FILE *dosya;
        dosya = fopen(dosyalar[i], "r");

        if(dosya == NULL)
            continue;

        while((c = getc(dosya)) != EOF)
        {
            putchar(c);
        }

        fclose(dosya);
        printf("\n");
    }
}

void plansifirla()
{
    char dosyalar[5][20]={"dersprogram.txt","sinavtarih.txt","kurs.txt","etkinlik.txt","hedef.txt"};
	char basliklar[5][30]={"Ders Programi","Sinav Takvimi","Kurslar","Topluluk Etkinlikleri","Hedefler"};
    int i;
    FILE *dosya;

    for(i = 0; i < 5; i++)
    {
    	dosya = fopen(dosyalar[i], "w");
	    fprintf(dosya, "--- %s ---\n",basliklar[i]);
	    fclose(dosya);

	}
}

