# BigDOS-Linux-cpp

## Cassandra script to create BigDOS application schema

```
CREATE KEYSPACE BigDOS_sys WITH replication = {'class': 'SimpleStrategy', 'replication_factor': '1'}  AND durable_writes = true;

CREATE TABLE BigDOS_sys.BigDOS_groups (
    groupid int PRIMARY KEY,
    displayname text,
    members set<int>,
	membernames set<text>
);

CREATE ROLE dba WITH PASSWORD = 'dba' AND LOGIN = true AND SUPERUSER = false;

CREATE TABLE BigDOS_sys.BigDOS_dba (
    loginrole text PRIMARY KEY,
    alwayscache boolean,
    cachefolder text,
    dbname text,
    displayname text,
    linux_belongedgroups set<bigint>,
    linux_primarygroupid bigint,
    linux_primarygroupname text,
    linux_userid bigint,
    mountfolder text,
    ttl_read bigint,
    ttl_write bigint,
    wosdel boolean,
    wosip text,
    wospolicy text,
	license_code text
);

insert into BigDOS_sys.BigDOS_dba(loginrole, displayname,linux_userid,  linux_primarygroupid ,linux_primarygroupname , linux_belongedgroups, wosip, wospolicy, wosdel,  dbname,  mountfolder, cachefolder,alwayscache, ttl_read, ttl_write, license_code)
values ('dba','dba',0, 0, 'Administrators', {0},'192.168.2.16', 'all', false,'BigDOS_app1','/root/BigDOS_app1',  '/root/BigDOS_app1.file',false, 600,600,'Evaluation');

GRANT SELECT ON KEYSPACE BigDOS_sys TO dba;
GRANT MODIFY ON KEYSPACE BigDOS_sys TO dba;

GRANT SELECT ON KEYSPACE BigDOS_app1 TO dba;
GRANT MODIFY ON KEYSPACE BigDOS_app1 TO dba;


CREATE ROLE shenzhen WITH PASSWORD = 'shenzhen' AND LOGIN = true AND SUPERUSER = false;

CREATE TABLE BigDOS_sys.BigDOS_shenzhen (
    loginrole text PRIMARY KEY,
    alwayscache boolean,
    cachefolder text,
    dbname text,
    displayname text,
    linux_belongedgroups set<bigint>,
    linux_primarygroupid bigint,
    linux_primarygroupname text,
    linux_userid bigint,
    mountfolder text,
    ttl_read bigint,
    ttl_write bigint,
    wosdel boolean,
    wosip text,
    wospolicy text,
	license_code text
);

insert into BigDOS_sys.BigDOS_shenzhen(loginrole,displayname, linux_userid,  linux_primarygroupid ,linux_primarygroupname , linux_belongedgroups, wosip, wospolicy, wosdel,  dbname,  mountfolder, cachefolder,alwayscache, ttl_read, ttl_write, license_code)
values ('shenzhen','demo user',10001, 10001, 'Common users', {10001},'192.168.2.16', 'all', false,'BigDOS_app1','/root/BigDOS_app1',  '/root/BigDOS_app1.file',false, 600,600,'Evaluation');

GRANT SELECT ON BigDOS_sys.BigDOS_shenzhen TO shenzhen;

GRANT SELECT ON KEYSPACE BigDOS_app1 TO shenzhen;
GRANT MODIFY ON KEYSPACE BigDOS_app1 TO shenzhen;

insert into BigDOS_sys.BigDOS_groups (groupid, displayname,members, membernames )
values (0,'Managers',{0},{'Manager'});
insert into BigDOS_sys.BigDOS_groups (groupid, displayname,members, membernames )
values (10001,'Common users',{10001},{'shenzhen'});
```

## Product Whitepaper can be found at: 
https://drive.google.com/open?id=0B0CNjRB_2n1GT2dERXJqdEtPRTQ 

