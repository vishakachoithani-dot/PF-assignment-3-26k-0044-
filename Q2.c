#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[]){
    if (argc!=2){
        printf("Invalid input");
        return 1;
    }
    FILE *fp;
    fp = fopen(argv[1],"r");
    if (fp==NULL){
        printf("Error opening file!");
        return 1;
    }
    int n,g;
    fscanf(fp,"%d",&n);
    fscanf(fp,"%d",&g);
    int** curr_grid = (int**)malloc(n*sizeof(int*));
    if(curr_grid == NULL){
        printf("Memory allocation failed.");
        fclose(fp);
        return 1;
}

    for(int i=0;i<n;i++){
        curr_grid[i] = (int*)malloc(n*sizeof(int));
        if (curr_grid[i] == NULL){
            printf("sorry! allocation failed.");
            fclose(fp);
            return 1;
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            fscanf(fp,"%d",&curr_grid[i][j]);
        }
    }
    int** next_grid = (int**)malloc(n*sizeof(int*));
    for(int i=0;i<n;i++){
        next_grid[i] = (int*)malloc(n*sizeof(int));
        if(next_grid == NULL){
        printf("Memory allocation failed.");
        fclose(fp);
        return 1;
}
        if (next_grid[i] == NULL){
            printf("sorry! allocation failed.");
            return 1;
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            fscanf(fp,"%d",&next_grid[i][j]);
        }
    }
   for(int r=0; r<g; r++)
{
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            int count = 0;
            for(int x=i-1; x<=i+1; x++)
            {
                for(int y=j-1; y<=j+1; y++)
                {
                    if(x>=0 && y>=0 && x<n && y<n)
                    {
                        if(curr_grid[x][y] == 1 && (i!=x || j!=y))
                        {
                            count++;
                        }
                    }
                }
            }
            if(curr_grid[i][j] == 1)
            {
                if(count < 2)
                {
                    next_grid[i][j] = 0;
                }
                else if(count == 2 || count == 3)
                {
                    next_grid[i][j] = 1;
                }
                else
                {
                    next_grid[i][j] = 0;
                }
            }
            else
            {
                if(count == 3)
                {
                    next_grid[i][j] = 1;
                }
                else
                {
                    next_grid[i][j] = 0;
                }
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            curr_grid[i][j]= next_grid[i][j];
        }
    }
}
for(int i = 0; i < n; i++){
    for(int j = 0; j < n; j++){
        printf("%d ", curr_grid[i][j]);
    }
    printf("\n");
}
for(int i=0;i<n;i++){
    free(curr_grid[i]);
    free(next_grid[i]);
}
free(curr_grid);
free(next_grid);
fclose(fp);
return 0;

}
