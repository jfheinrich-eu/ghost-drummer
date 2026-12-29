'use strict'

const test = require('node:test')
const assert = require('node:assert/strict')
const {eligible, approve} = require('../.github/scripts/bot-approval.cjs')

function fixture() {
  const repository = {id: 1}
  const head = {repo: repository, ref: 'topic', sha: 'a'.repeat(40)}
  const base = {ref: 'main', sha: 'b'.repeat(40)}
  const pr = {number: 7, user: {login: 'jfheinrich'}, draft: false, state: 'open',
    head, base: {repo: repository, ...base}}
  const run = {id: 10, event: 'pull_request', path: '.github/workflows/commit-policy.yml',
    head_sha: head.sha, head_branch: head.ref, head_repository: repository, repository,
    pull_requests: [{number: 7, base, head: {sha: head.sha}}], status: 'completed',
    conclusion: 'success', run_attempt: 2}
  const context = {repo: {owner: 'owner', repo: 'project'}, payload: {repository, workflow_run: run}}
  const codeql = {...structuredClone(run), id: 11, path: '.github/workflows/codeql.yml'}
  const runs = [run, codeql]
  const actor = {login: 'jfheinrich-bot'}
  const reviews = []
  const jobs = ['validate', 'Analyze C++'].map(name => ({name, status: 'completed', conclusion: 'success'}))
  const github = {
    paginate: async () => reviews,
    rest: {
      pulls: {get: async () => ({data: {...pr, base: {...pr.base}}})},
      actions: {
        listWorkflowRuns: async query => {
          assert.equal(query.head_sha, run.head_sha)
          assert.equal(query.event, 'pull_request')
          const selected = runs.filter(r => r.path.endsWith('/' + query.workflow_id))
          return {data: {workflow_runs: selected, total_count: selected.length}}
        },
        listJobsForWorkflowRunAttempt: async query => {
          assert.equal(query.attempt_number, runs.find(r => r.id === query.run_id).run_attempt)
          const index = query.run_id === run.id ? 0 : 1
          return {data: {total_count: 1, jobs: [jobs[index]]}}
        }
      }
    }
  }
  async function botRequest(path, input) {
    if (path === '/user') return actor
    assert.equal(path, '/repos/owner/project/pulls/7/reviews')
    assert.equal(input.event, 'APPROVE')
    assert.equal(input.commit_id, run.head_sha)
    reviews.push({user: actor, state: 'APPROVED', commit_id: input.commit_id})
  }
  let gate
  return {pr, run, runs, codeql, jobs, actor, reviews,
    gate: async () => {
      gate = await eligible(github, context)
      return gate?.number
    },
    write: () => approve(github, context, gate, botRequest)}
}

test('approve once for this owner and exact commit', async () => {
  const f = fixture()
  assert.equal(await f.gate(), 7)
  await f.write()
  await f.write()
  assert.equal(f.reviews.length, 1)
})

for (const [name, change] of Object.entries({
  'missing base': f => { delete f.run.pull_requests[0].base },
  'different target SHA': f => { f.pr.base.sha = 'e'.repeat(40) },
  'different CodeQL base': f => { f.codeql.pull_requests[0].base.sha = 'd'.repeat(40) },
  'missing CodeQL base': f => { delete f.codeql.pull_requests[0].base },
  'wrong CodeQL branch': f => { f.codeql.pull_requests[0].base.ref = 'other' },
  draft: f => { f.pr.draft = true },
  closed: f => { f.pr.state = 'closed' },
  author: f => { f.pr.user.login = 'other' },
  fork: f => { f.pr.head.repo = {id: 2} },
  target: f => { f.pr.base.ref = 'other' },
  stale: f => { f.pr.head.sha = 'b'.repeat(40) },
  ambiguous: f => { f.run.pull_requests.push({number: 9}) },
  unrelated: f => { f.run.path = '.github/workflows/other.yml' },
  missing: f => { f.runs.pop() },
  failed: f => { f.codeql.conclusion = 'failure' },
  pending: f => { f.codeql.status = 'queued' },
  skipped: f => { f.jobs[0].conclusion = 'skipped' },
  renamed: f => { f.jobs[1].name = 'other' },
  superseded: f => { f.runs.push({...f.codeql, id: 12, status: 'in_progress'}) }
})) test('deny ' + name, async () => {
  const f = fixture()
  change(f)
  assert.equal(await f.gate(), undefined)
})

test('recheck after a push and respect dismissed reviews', async () => {
  const f = fixture()
  assert.equal(await f.gate(), 7)
  f.pr.head.sha = 'c'.repeat(40)
  await f.write()
  assert.equal(f.reviews.length, 0)
  f.pr.head.sha = f.run.head_sha
  f.reviews.push({user: f.actor, state: 'DISMISSED', commit_id: f.run.head_sha})
  await f.write()
  assert.equal(f.reviews.length, 1)
})

test('refuse a different review identity', async () => {
  const f = fixture()
  assert.equal(await f.gate(), 7)
  f.actor.login = 'other'
  await assert.rejects(f.write(), /review bot/)
  assert.equal(f.reviews.length, 0)
})

for (const [name, change] of Object.entries({
  'new queued run': f => { f.runs.push({...f.codeql, id: 12, status: 'queued'}) },
  'pending association': f => { f.runs.push({...f.codeql, id: 12, pull_requests: []}) },
  'new run on another base': f => {
    const newer = structuredClone(f.codeql)
    newer.pull_requests[0].base.sha = 'e'.repeat(40)
    f.runs.push({...newer, id: 12})
  },
  'failed job': f => { f.jobs[0].conclusion = 'failure' },
  'cancelled run': f => { f.codeql.conclusion = 'cancelled' },
  'new successful attempt': f => { f.codeql.run_attempt++ },
  'different successful run': f => { f.runs.push({...f.codeql, id: 12}) },
  'moved base': f => { f.pr.base.sha = 'd'.repeat(40) },
  'lost association': f => { f.codeql.pull_requests = [] }
})) test('withhold approval after ' + name, async () => {
  const f = fixture()
  assert.equal(await f.gate(), 7)
  change(f)
  await f.write()
  assert.equal(f.reviews.length, 0)
})
