#include<stdio.h>
#include<stdlib.h>
#include<math.h>
# define g 9.81
# define pi 3.14159265359
int main(){
    
     float initial_velocity;
     float theta;
     printf("ENTER THE INITIAL VELOCITY OF THE PROJECTILE\n");
     scanf("%f",&initial_velocity);

     printf("ENTER THE ANGLE OF PROJECTION\n");
     scanf("%f",&theta);
     float theta_rad = theta * 3.14 / 180.0;
     float Time_of_flight=(2*initial_velocity*sin(theta_rad))/g;

    float time =0;
    float dt=0.1;
    
    FILE *data_file=fopen("data.txt","w");

    if(data_file==NULL){
        printf("unable to open data.txt file");
    }
    float x;
    float y;
    while(time <Time_of_flight){

         x=initial_velocity*cos(theta_rad)*time;
         y=initial_velocity*sin(theta_rad)*time-(g*time*time)/2.0;

         fprintf(data_file,"%.2f  %.2f\n",x,y);

         time+=dt;
    }
  
  fclose(data_file);

  printf("data successfully written\n");


  FILE *gp=popen("gnuplot -persistent", "w");
  if(gp==NULL){
    printf("error opening gnuplot pipe\n");
    exit(EXIT_FAILURE);
  }
  
   fprintf(gp,"set title 'trajectory of the projectile'\n");
   fprintf(gp,"set xlabel 'x(m)'\n");
   fprintf(gp,"set ylabel 'y(m)'\n");
   fprintf(gp,"plot 'data.txt' with lines\n");
   fflush(gp);
    pclose(gp);
    getchar();

    
}