#include "enigmetf.h"


void InitEnigme(enigmetf *e,char *nomfichier[]){   
 
	nomfichier[100];


	FILE *fquestion=NULL;
	FILE *freponse=NULL;
	FILE *fvraireponse=NULL;
	
	e->pos_selected=0;
	e->background= IMG_Load("img/background.png");
	e->button= IMG_Load("img/button.png");
	e->button_s= IMG_Load("img/button_s.png");

	TTF_Init();


	SDL_Color couleur = {0,0,0}; 

	(*e).police = TTF_OpenFont("arial.ttf", 30);
	e->police1 = TTF_OpenFont("arial.ttf", 20);
	  
	char questionn[50];
	
	srand(time(NULL)); 
	e->num_question=rand()%4;   

	while(e->num_question==0){
		srand(time(NULL));
		e->num_question=rand()%4;
	}
	 
	sprintf(*nomfichier,"questions.txt"); 

	fquestion=fopen(*nomfichier,"r+");
	if(fquestion!=NULL){

		int test=1;
		while (fgets(questionn, 50, fquestion) &&(test!=e->num_question)){ 
			test++;
		}
		
		fclose(fquestion);
	}
	
	char reponse[20];

	int min,max;
    switch(e->num_question)
    {
    	case 1:
    	{
    		min=0;
    		max=2;
    		break;
    	}
    	case 2:
    	{
    		min=3;
    		max=5;
    		break;
    	}
    	case 3:
    	{
    		min=6;
    		max=8;
    		break;
    	}
    }


	freponse=fopen("reponses.txt","r+");
	if(freponse!=NULL){

		int test=0;
		while (fgets((reponse), 15, freponse) &&(test<max)){	
			
			if(test>=min){
				e->reponses[test-min]=TTF_RenderText_Blended(e->police1, reponse, couleur); 
			}
			test++;
		}	
		
		fclose(freponse);
	}
	
 
	


	
	fvraireponse=fopen("vraireponses.txt","r+");
	if(fvraireponse!=NULL){
		
		int test=1;
		while (fgets((reponse), 15, fvraireponse)){
			
			if(test==e->num_question){ 
				printf("%s\n",reponse);
				e->reponses[2]=TTF_RenderText_Blended(e->police1, reponse, couleur); 
			}
			test++;
		}
		fclose(freponse);
	}

	srand(time(NULL));
	e->positionVraiReponse=rand()%4; 

	while(e->positionVraiReponse==0){
		srand(time(NULL));
		e->positionVraiReponse=rand()%4;
	}
	printf("%d\n",e->positionVraiReponse);

	e->question = TTF_RenderText_Blended(e->police, questionn, couleur);

	e->pos_question.x=476;
	e->pos_question.y=285;
 
	e->pos_reponse1.x=505;
	e->pos_reponse1.y=487;


	e->pos_reponse2.x=291;
	e->pos_reponse2.y=600;

	e->pos_reponse3.x=700;
	e->pos_reponse3.y=600;

	e->pos_reponse1txt.x=e->pos_reponse1.x+100;
	e->pos_reponse1txt.y=487+33;

	e->pos_reponse2txt.x=291+100;
	e->pos_reponse2txt.y=600+33;

	e->pos_reponse3txt.x=700+100;
	e->pos_reponse3txt.y=600+33;
 

}

void afficherEnigme(enigmetf e,SDL_Surface *ecran){

	
	SDL_BlitSurface(e.background, NULL, ecran, NULL);
	SDL_Flip(ecran);
	
	SDL_BlitSurface(e.question, NULL, ecran, &e.pos_question);
	SDL_Flip(ecran);
	

	switch(e.positionVraiReponse){
		case 1:{

			switch(e.pos_selected){
			case 1:
			{
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);

			}
			break;
			case 2:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
			
			}
			break;
			case 3:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				SDL_Flip(ecran);
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				SDL_Flip(ecran);
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse3);
				SDL_Flip(ecran);

				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse1txt);
				SDL_Flip(ecran);
				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse2txt);
				SDL_Flip(ecran);
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
	
			}
			break;
			default:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
				}
			}	
			break;
		}
		case 2:{
			switch(e.pos_selected){
			case 1:
			{
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);

			}
			break;
			case 2:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
			
			}
			break;
			case 3:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
	
			}
			break;
			default:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
				}
			}
			break;
		}
		case 3:{
			switch(e.pos_selected){
			case 1:
			{
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);

			}
			break;
			case 2:                       
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
			
			}
			break;
			case 3:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button_s, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
	
			}
			break;
			default:
			{
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse1);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse2);
				
				SDL_BlitSurface(e.button, NULL, ecran, &e.pos_reponse3);
				

				SDL_BlitSurface(e.reponses[0], NULL, ecran, &e.pos_reponse1txt);
				
				SDL_BlitSurface(e.reponses[1], NULL, ecran, &e.pos_reponse2txt);
				
				SDL_BlitSurface(e.reponses[2], NULL, ecran, &e.pos_reponse3txt);
				SDL_Flip(ecran);
				}
			}

			break;
		}
	}
	
	SDL_Delay(100);
}

void verify_enigme(enigmetf *e,SDL_Surface*ecran){

	SDL_Rect pos={270,330}; 
	if(e->positionVraiReponse==e->pos_selected)
	{
		printf("You win\n");
		SDL_Surface *win;
		win=IMG_Load("img/youwin.png");
		SDL_BlitSurface(win, NULL, ecran,&pos);
		SDL_Flip(ecran);

	}
	else
	{
		SDL_Surface *lost;
		lost=IMG_Load("img/youlost.png");
		SDL_BlitSurface(lost, NULL, ecran, &pos);
		SDL_Flip(ecran);
		printf("You lost\n");
	}
	SDL_Delay(2000);

}

void free_Surface_enigme(enigmetf e){

	SDL_FreeSurface(e.background);
	SDL_FreeSurface(e.question);
	SDL_FreeSurface(e.reponses[0]);
	SDL_FreeSurface(e.reponses[1]);
	SDL_FreeSurface(e.reponses[2]);
	SDL_FreeSurface(e.button);
	SDL_FreeSurface(e.button_s);
}































