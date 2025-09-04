#include <bits/stdc++.h>
using namespace std;
#define loop(i,n) for(int i=0;i<n;i++)
#define ALL(v) v.begin(),v.end()
#define pii pair <int,int>
#define ff first
#define ss second
#define pb push_back
vector <double> pr;
vector <int> random_permutation(int N){
    vector <int> a(N);
    loop(i,N){
        a[i]=i;
    }
    for (int i=N-1;i>0;i--)
        swap(a[i],a[rand()%(i+1)]);
    return a;
}
void cross(vector <vector <int> > &job_new,int idx,int j_no,int lo,int hi,vector <int> jo1,vector <int> jo2){
    vector <int> jo1idx(j_no),jo2idx(j_no);
    vector <int> jo1_new=jo1,jo2_new=jo2;

    loop(i,j_no){
        jo1idx[jo1[i]]=i;
        jo2idx[jo2[i]]=i;
    }
    for(int i=lo;i<=hi;i++){
        swap(jo1_new[i],jo1_new[jo1idx[jo2[i]]]);
        swap(jo2_new[i],jo2_new[jo2idx[jo1[i]]]);
        int l1=jo1_new[i],r1=jo1_new[jo1idx[jo2[i]]];
        int l2=jo2_new[i],r2=jo2_new[jo2idx[jo1[i]]];

        swap(jo1idx[l1],jo1idx[r1]);
        swap(jo2idx[l2],jo2idx[r2]);
    }
    job_new[idx]=jo1_new;
    job_new[idx+1]=jo2_new;
}
int makespan(int ma_no,int job_no,vector <vector <int> > job_t){
    vector <int> curt(job_no);

    loop(i,ma_no){
        vector <int> ncurt(job_no);
        ncurt[0]=curt[0]+job_t[i][0];
        for(int j=1;j<job_no;j++){
            ncurt[j]=max(curt[j],ncurt[j-1])+job_t[i][j];
        }
        curt=ncurt;
    }
    return curt[job_no-1];
}
pii cross_point(int job_no){
    vector <int> randv=random_permutation(job_no);
    int lo_cross=min(randv[0],randv[1]);//0-based
    int hi_cross=max(randv[0],randv[1]);
    return {lo_cross,hi_cross};
}
void gen(int num){
    pr.pb(0);
    for(int i=1;i<=num;i++){
    double k=(double)2*i/(num*(num+1));
    pr.pb(pr.back()+k);
}
}
bool cmp(pii a,pii b){
    if(a.ff>b.ff) return true;
    return false;
}
vector <int> wheel(int pop,vector <pii> fit){
    vector <int> ret(pop);
    loop(i,pop){
        double x=(double)rand()/(RAND_MAX+1.0);
        int idx=upper_bound(ALL(pr),x)-pr.begin();
        idx--;
        ret[i]=fit[idx].ss;
}
return ret;
}

int main(){
    //initial
    srand(time(0));
    int job_no,machine_no;
    cin>>job_no>>machine_no;
    int pop=20;//parent
    gen(pop);
    int fitmax=1e6;
    double poss_mutation=0.1;
    vector <vector <int> > job_time_ini(machine_no,vector <int>(job_no));
    vector <vector <int> > job_order_out(pop);
    //test
    for(int i=0;i<machine_no;i++){
        for(int j=0;j<job_no;j++){
            cin>>job_time_ini[i][j];
        }
    }

    vector <int> max_order;
    max_order=random_permutation(job_no);
    vector <vector <int> > job_order_old(pop,vector <int>(job_no)),job_order_new(pop,vector <int>(job_no));
    loop(i,pop){
        job_order_old[i]=random_permutation(job_no);
    }

    if(job_no<=10){//dfs
        vector <int> v(job_no);
        loop(i,job_no) v[i]=i;
        int minn=1e9;
        do{
            vector <vector <int> > job_time(machine_no,vector <int>(job_no));
            //change_order
            loop(j,machine_no){
                loop(k,job_no){
                    job_time[j][k]=job_time_ini[j][v[k]];
                }
            }
            cout<<makespan(machine_no,job_no,job_time)<<"  ";
            for(auto it:v) cout<<it<<" ";
            cout<<"\n";

        }while(next_permutation(ALL(v)));
        return 0;
    }

    int t=100;
    loop(k,t){
        fitmax=1e6;
        for(int i=0;i<pop-1;i+=2){
        //cross
            pii c1=cross_point(job_no);
            cross(job_order_new,i,job_no,c1.ff,c1.ss,job_order_old[i],job_order_old[i+1]);
        }
        loop(i,pop){
            double x=(double)rand()/(RAND_MAX+1.0);
            if(x<=poss_mutation){
            pii c2=cross_point(job_no);
            swap(job_order_new[i][c2.ff],job_order_new[i][c2.ss]);
            }
        }
        vector <pii> fitness(pop);
        loop(i,pop){
            vector <vector <int> > job_time(machine_no,vector <int>(job_no));
            //change_order
            loop(j,machine_no){
                loop(k,job_no){
                    job_time[j][k]=job_time_ini[j][job_order_new[i][k]];
                }
            }

            fitness[i].ff=makespan(machine_no,job_no,job_time);
            fitness[i].ss=i;
        }
        sort(ALL(fitness),cmp);
        job_order_out.pb(job_order_new[fitness[pop-1].ss]);
        vector <int> select_series(pop);
        select_series=wheel(pop,fitness);
        cout<<fitness[pop-1].ff<<"  ";

        cout<<"\n";
        loop(i,pop){
            job_order_old[i]=job_order_new[select_series[i]];
        }
    }
    for(auto it:job_order_out){
        for(auto it2:it){
            cout<<it2<<" ";
        }
        cout<<"\n";
    }
    return 0;
}
