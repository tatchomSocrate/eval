#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

typedef struct Noeud
{
    char data;
    struct Noeud* suiv;
}Noeud;
typedef struct Pile
{
    struct Noeud* tete;
}Pile;

typedef struct MapNode{
    char key;
    double value;
    struct MapNode* suiv;
}MapNode;
typedef struct Map{
    struct MapNode* tete;
}Map;

void add(Map* map, char key, double value);
void update(Map* map, char key, double value);
double get(Map* map, char key);
int len(Map* map);
void afficherMap(Map* map);
void supprimerMap(Map* map);

void empiler(Pile* pile, char data);
char depiler(Pile* pile);
char top(Pile* pile);
void supprimer(Pile* pile);
void afficher(Pile* pile);
int taille(Pile* pile);

 
/**
 * cette fonction prend en entree la chaine entree par l'utilisateur puis rerourne un nombre contenant
 * les lettres de l'alphabet representant chaque nombre et ajoute les parentheses en debut et fin de la chaine
 * et remplir la Hasmap des nombres et celle des operateurs
*/ 
char* initialize(const char* input, Map* numbers); 
char* infixToPostfix(const char* infix);
double eval(char* posfix, Map* numbers);

int main(void){
    printf("Bienvenue dans mon programme d'evaluation d'une expression arithmetique !!!\n");
    printf("Veuillez entrer une chaine valide ou 'exit' pour quiter le programme\n\n");
    char entree[50];
    char *chaine, *postfix;
    double result;
    Map map;
    map.tete=NULL;
    while(1){
        printf(">> ");
        scanf("%s", entree);
        if(strcmp(entree, "exit")==0)return 0;
        chaine=initialize(entree, &map);
        postfix=infixToPostfix(chaine);
        result=eval(postfix, &map);
        printf("%lf\n", result);

        free(chaine);
        free(postfix);
        supprimerMap(&map);
    }
    return 0;
}

/*
    printf("%s\n", chaine);   
    printf("%s\n", postfix);  
    afficherMap(&map);
*/

void empiler(Pile* pile, char data){
    Noeud* nouv=malloc(sizeof(Noeud));
    nouv->data=data;
    if(pile->tete==NULL){
        nouv->suiv=NULL;
        pile->tete=nouv;
    }else{
        nouv->suiv=pile->tete;
        pile->tete=nouv;
    }
}
char depiler(Pile* pile){
    char top;
    if(pile->tete!=NULL){
        Noeud* tmp=pile->tete;
        top=tmp->data;
        pile->tete=pile->tete->suiv;
        free(tmp);        
        return top;
    }else{
        return '\0';
    }
}

char top(Pile* pile){
    if(pile->tete!=NULL){  
        return pile->tete->data;
    }else{
        return '\0';
    }
}

int taille(Pile* pile){
    int count=0;
    for(Noeud* tmp=pile->tete; tmp!=NULL; tmp=tmp->suiv){
        count++;       
    }
    return count;
}
void supprimer(Pile* pile){
    while(pile->tete!=NULL){
        Noeud* tmp=pile->tete;
        pile->tete=pile->tete->suiv;
        free(tmp);     
    }
}
void afficher(Pile* pile){
    printf("valeur :");
    for(Noeud* tmp=pile->tete; tmp!=NULL; tmp=tmp->suiv){
        printf(" %c", tmp->data);       
    }
    printf("\n");
}
char* initialize(const char* input, Map* numbers){
    Pile pile;
    pile.tete=NULL;
    empiler(&pile, '(');
    char c='A';
    char buffer[20];
    for(int i=0; input[i]!='\0'; i++){
        if(input[i]=='(' || input[i]==')' || input[i]=='+' || input[i]=='-' || 
           input[i]=='*' || input[i]=='/' || input[i]=='^'){
            empiler(&pile, input[i]);
        }else{
            int index=0;
            int j;
            for(j=i; input[j]!=')' && input[j]!='+' && input[j]!='-' && 
                         input[j]!='*' && input[j]!='/' && input[j]!='^' && input[j]!='\0'; j++){
                 buffer[index]=input[j];               
                 index++;   
            }
            buffer[index]='\0';
            add(numbers, c, atof(buffer));
            empiler(&pile, c);
            do{
                c++;
            }while(c=='+' || c=='-' || c=='*' || c=='/' || c=='^' || c=='\0' || c=='(' || c==')');
            i=j-1;
        }
   }
   empiler(&pile, ')');
   int length=taille(&pile);
   char* ans=malloc(sizeof(char)*length+1);
   ans[length]='\0';
   for(Noeud* tmp=pile.tete; tmp!=NULL; tmp=tmp->suiv){
        length--;
        ans[length]=tmp->data;       
   }
   supprimer(&pile);
   pile.tete=NULL;
   return ans;
}

void add(Map* map, char key, double value){
    MapNode* nouv=malloc(sizeof(MapNode));
    nouv->key=key;
    nouv->value=value;
    if(map->tete==NULL){
        nouv->suiv=NULL;
        map->tete=nouv;
    }else{
        nouv->suiv=map->tete;
        map->tete=nouv;
    }
}
void update(Map* map, char key, double value){
    for(MapNode* tmp=map->tete; tmp!=NULL; tmp=tmp->suiv){
        if(tmp->key==key){
            tmp->value=value;
            return;
        }       
    }
}
double get(Map* map, char key){
    for(MapNode* tmp=map->tete; tmp!=NULL; tmp=tmp->suiv){
        if(tmp->key==key){
            return tmp->value;
        }       
    }
}
int len(Map* map){
    int count=0;
    for(MapNode* tmp=map->tete; tmp!=NULL; tmp=tmp->suiv){
        count++;
    }
}
void supprimerMap(Map* map){
    while(map->tete!=NULL){
        MapNode* tmp=map->tete;
        map->tete=map->tete->suiv;
        free(tmp);     
    }
}
void afficherMap(Map* map){
    for(MapNode* tmp=map->tete; tmp!=NULL; tmp=tmp->suiv){
        printf("%c -> %lf\n",tmp->key, tmp->value);       
    }
}
char* infixToPostfix(const char* infix){
    Pile stack, result;
    stack.tete=NULL;
    result.tete=NULL;
    for(int i=0; infix[i]!='\0'; i++){
        switch (infix[i])
        {
            case '(':
                empiler(&stack, '(');
                break;
            case '+':
                repeat1:
                if(top(&stack)=='*' || top(&stack)=='/' || top(&stack)=='^'){
                    empiler(&result, depiler(&stack));
                    goto repeat1;
                }
                empiler(&stack, '+');
                break;
            case '-':
                repeat2:
                if(top(&stack)=='*' || top(&stack)=='/' || top(&stack)=='^'){
                    empiler(&result, depiler(&stack));
                    goto repeat2;
                }
                empiler(&stack, '-');
                break;
            case '*':
                repeat3:
                if(top(&stack)=='^'){
                    empiler(&result, depiler(&stack));
                    goto repeat3;
                }
                empiler(&stack, '*');
                break;
            case '/':
                repeat4:
                if(top(&stack)=='^'){
                    empiler(&result, depiler(&stack));
                    goto repeat4;
                }
                empiler(&stack, '/'); 
                break;
            case '^':
                empiler(&stack, '^');
                break; 
            case ')':
                loop:
                switch (depiler(&stack))
                {
                    case '+':
                        empiler(&result, '+');
                        goto loop;
                    case '-':
                        empiler(&result, '-');
                        goto loop;
                    case '/':
                        empiler(&result, '/');
                        goto loop;
                    case '*':
                        empiler(&result, '*');
                        goto loop;    
                    case '^':
                        empiler(&result, '^');
                        goto loop;          
                    default: // '('

                        break;
                }
                break;                       
            default: // operande
                empiler(&result, infix[i]);
                break;
        }
    }
    int length=taille(&result);
    char* posfix=malloc(sizeof(char)*length+1);
    posfix[length]='\0';
    for(Noeud* tmp=result.tete; tmp!=NULL; tmp=tmp->suiv){
        length--;
        posfix[length]=tmp->data;       
    }
    supprimer(&result);
    supprimer(&stack);
    result.tete=NULL;
    stack.tete=NULL;
    return posfix;
}

double eval(char* postfix, Map* numbers){
    if(strlen(postfix)==1)return get(numbers, postfix[0]);
    int i;
    for(i=0; postfix[i]!='+' && postfix[i]!='-' && postfix[i]!='*' && postfix[i]!='/' && postfix[i]!='^'; i++);
    switch (postfix[i])
    {
        case '+':
            update(numbers, postfix[i-2], get(numbers, postfix[i-2])+get(numbers, postfix[i-1]));
            break;
        case '-':
            update(numbers, postfix[i-2], get(numbers, postfix[i-2])-get(numbers, postfix[i-1]));
            break;
        case '*':
            update(numbers, postfix[i-2], get(numbers, postfix[i-2])*get(numbers, postfix[i-1]));
            break;
        case '/':
            update(numbers, postfix[i-2], get(numbers, postfix[i-2])/get(numbers, postfix[i-1]));
            break;
        case '^':
            update(numbers, postfix[i-2], pow(get(numbers, postfix[i-2]), get(numbers, postfix[i-1])));
            break;
    }

    // Supprimer l'operateur et l' operande qui le precede
    int count=strlen(postfix)-1; 
    for(int j=i-1; j<=count; j++){
        postfix[j]=postfix[j+1];
    }
    for(int j=i-1; j<count; j++){
        postfix[j]=postfix[j+1];
    }
    ///////////////////////////////////////////////////////

    eval(postfix, numbers);
}
